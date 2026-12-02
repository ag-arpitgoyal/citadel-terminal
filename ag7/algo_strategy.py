import json
import os
from pathlib import Path
import platform
import subprocess
import sys
import time

import gamelib
from gamelib.util import BANNER_TEXT, debug_write, get_command, send_command


class Position:
    def __init__(self, x, y):
        self.x = int(x)
        self.y = int(y)


def to_index(x, y):
    return (int(x) * 100) + int(y)


def _resolve_base_dir():
    script_name = "algo_strategy.py"
    search_roots = []

    try:
        search_roots.append(Path(__file__).resolve().parent)
    except Exception:
        pass

    search_roots.append(Path.cwd().resolve())

    for root in list(search_roots):
        search_roots.extend(root.parents)

    seen = set()
    for root in search_roots:
        if root in seen:
            continue
        seen.add(root)
        if (root / script_name).exists() and (root / "java2cpp_game").exists():
            return root

    try:
        return Path(__file__).resolve().parent
    except Exception:
        return Path.cwd().resolve()


THIS_DIR = _resolve_base_dir()


def _engine_cli_candidates(base_dir):
    engine_dir = base_dir / "java2cpp_game"
    system = platform.system()
    machine = platform.machine().lower()
    candidates = []
    if system == "Linux":
        candidates.append(base_dir / "java2cpp_engine_cli_linux_amd64")
        candidates.append(engine_dir / "java2cpp_engine_cli_linux_amd64")
    if system == "Darwin" and machine in {"arm64", "aarch64"}:
        candidates.append(base_dir / "java2cpp_engine_cli")
        candidates.append(engine_dir / "java2cpp_engine_cli")
    candidates.append(base_dir / "java2cpp_engine_cli")
    candidates.append(base_dir / "java2cpp_engine_cli_linux_amd64")
    candidates.append(engine_dir / "java2cpp_engine_cli")
    candidates.append(engine_dir / "java2cpp_engine_cli_linux_amd64")
    return candidates


def _resolve_engine_cli(base_dir):
    for candidate in _engine_cli_candidates(base_dir):
        if candidate.exists() and os.access(candidate, os.X_OK):
            return candidate
    return _engine_cli_candidates(base_dir)[0]
if str(THIS_DIR) not in sys.path:
    sys.path.insert(0, str(THIS_DIR))

TURN_TIME_BUDGET_SECONDS = float(os.environ.get("C1_TURN_TIME_BUDGET_SECONDS", "40.0"))
REACTIVE_EDGE_PATH_TURRET_TILES = {
    (0, 13),
    (27, 13),
}
RIGHT_EDGE_TOP_SCOUT_EXCLUSION_COUNT = 5

class Java2CppPlanner:
    def __init__(self):
        self.config = None
        self.support_cost = 0.0
        self.support_range = 0.0
        self.support_shield = 0.0
        self.turret_cost = 0.0
        self.turret_range = 0.0
        self.scout_cost = 0.0
        self.scout_health = 0.0
        self.scout_hit_radius = 0.0
        self.turret_damage = 0.0
        self.scout_hand = ""
        self.emp_hand = ""
        self.scrambler_hand = ""
        self.support_hand = ""
        self.turret_hand = ""
        self.last_search_summary = ""
        self._friendly_turn_history = []
        self._friendly_turn_lookup = {}
        self._friendly_units = {}
        self._enemy_turn_history = []
        self._enemy_turn_lookup = {}
        self._enemy_units = {}
        self._enemy_structure_turn_history = []
        self._enemy_structure_turn_lookup = {}
        self._enemy_structures = {}
        self._friendly_spawn_seen_ids = set()
        self._friendly_breach_seen_ids = set()
        self._friendly_death_seen_ids = set()
        self._enemy_spawn_seen_ids = set()
        self._enemy_breach_seen_ids = set()
        self._enemy_death_seen_ids = set()
        self._enemy_structure_spawn_seen_ids = set()
        self._enemy_structure_death_seen_ids = set()
        self._enemy_structure_upgrade_seen_ids = set()
        self._predicted_enemy_scout_paths = {}
        self._friendly_turret_damage_by_turn = {}
        self._fast_reactive_spawn_marks = {}
        self._enemy_compute_ms_by_turn = {}
        self.scored_on_seen = set()
        self.scored_on_locations = []
        self._unit_index_to_engine = {}
        self._engine_cli_path = _resolve_engine_cli(THIS_DIR)
        self.strict_enemy_compute_ms_threshold = 10.0
        self.fast_enemy_compute_ms_threshold = 59.0
        self.opposite_edge_breach_tolerance = float(
            os.environ.get("C1_OPPOSITE_EDGE_BREACH_TOLERANCE", "0.0")
        )

    def on_game_start(self, config):
        self.config = config
        self._friendly_turn_history = []
        self._friendly_turn_lookup = {}
        self._friendly_units = {}
        self._enemy_turn_history = []
        self._enemy_turn_lookup = {}
        self._enemy_units = {}
        self._enemy_structure_turn_history = []
        self._enemy_structure_turn_lookup = {}
        self._enemy_structures = {}
        self._friendly_spawn_seen_ids = set()
        self._friendly_breach_seen_ids = set()
        self._friendly_death_seen_ids = set()
        self._enemy_spawn_seen_ids = set()
        self._enemy_breach_seen_ids = set()
        self._enemy_death_seen_ids = set()
        self._enemy_structure_spawn_seen_ids = set()
        self._enemy_structure_death_seen_ids = set()
        self._enemy_structure_upgrade_seen_ids = set()
        self._predicted_enemy_scout_paths = {}
        self._friendly_turret_damage_by_turn = {}
        self._fast_reactive_spawn_marks = {}
        self._enemy_compute_ms_by_turn = {}
        self.scored_on_seen = set()
        self.scored_on_locations = []
        self._unit_index_to_engine = {
            0: "wall",
            1: "support",
            2: "turret",
            3: "scout",
            4: "emp",
            5: "scrambler",
        }
        self.support_hand = config["unitInformation"][1]["shorthand"]
        self.turret_hand = config["unitInformation"][2]["shorthand"]
        self.scout_hand = config["unitInformation"][3]["shorthand"]
        self.emp_hand = config["unitInformation"][4]["shorthand"]
        self.scrambler_hand = config["unitInformation"][5]["shorthand"]

        support_info = config["unitInformation"][1]
        scout_info = config["unitInformation"][3]
        turret_info = config["unitInformation"][2]

        self.support_cost = float(support_info.get("cost1", 0.0))
        self.support_range = float(support_info.get("shieldRange", 0.0))
        self.support_shield = float(support_info.get("shieldPerUnit", 0.0))
        self.turret_cost = float(turret_info.get("cost1", 0.0))
        self.turret_range = float(turret_info.get("attackRange", 0.0))
        self.scout_cost = float(scout_info.get("cost2", 0.0))
        self.scout_health = float(scout_info.get("startHealth", 0.0))
        self.scout_hit_radius = float(scout_info.get("getHitRadius", 0.0))
        self.turret_damage = float(turret_info.get("attackDamageWalker", 0.0))

    def load_opening_book(self, _book):
        return None

    def set_turn_deadline(self, _max_seconds=40.0):
        return None

    def _debug_decision_timing(self, turn_number, scout_seconds, turret_seconds):
        debug_write(
            f"Turn {turn_number} decision timing: "
            f"scout_sim_ms={scout_seconds * 1000.0:.2f} "
            f"turret_sim_ms={turret_seconds * 1000.0:.2f}"
        )

    def _mobile_hand(self, unit_type):
        if unit_type == 3:
            return self.scout_hand
        if unit_type == 4:
            return self.emp_hand
        if unit_type == 5:
            return self.scrambler_hand
        return None

    def _destroy_cause_from_enemy_unit_type(self, unit_type):
        if unit_type == 2:
            return "defense"
        if unit_type == 5:
            return "interceptor"
        if unit_type in {3, 4}:
            return "other"
        return "unknown"

    def _ensure_friendly_turn(self, turn_number):
        turn = self._friendly_turn_lookup.get(turn_number)
        if turn is None:
            turn = {"turn": turn_number, "unit_ids": []}
            self._friendly_turn_lookup[turn_number] = turn
            self._friendly_turn_history.append(turn)
        return turn

    def _ensure_enemy_turn(self, turn_number):
        turn = self._enemy_turn_lookup.get(turn_number)
        if turn is None:
            turn = {"turn": turn_number, "unit_ids": []}
            self._enemy_turn_lookup[turn_number] = turn
            self._enemy_turn_history.append(turn)
        return turn

    def _ensure_enemy_structure_turn(self, turn_number):
        turn = self._enemy_structure_turn_lookup.get(turn_number)
        if turn is None:
            turn = {"turn": turn_number, "structure_ids": []}
            self._enemy_structure_turn_lookup[turn_number] = turn
            self._enemy_structure_turn_history.append(turn)
        return turn

    def _structure_type_from_index(self, unit_index):
        return self._unit_index_to_engine.get(int(unit_index))

    def _is_stationary_type_index(self, unit_index):
        return int(unit_index) in {0, 1, 2}

    def _structure_health_from_config(self, unit_index, upgraded=False):
        unit_config = self.config["unitInformation"][int(unit_index)]
        if upgraded:
            upgrade_config = unit_config.get("upgrade", {})
            return float(upgrade_config.get("startHealth", unit_config.get("startHealth", 0.0)))
        return float(unit_config.get("startHealth", 0.0))

    def _structure_payload_from_config(self, unit_index, x, y, upgraded=False):
        return {
            "type": self._structure_type_from_index(unit_index),
            "x": int(x),
            "y": int(y),
            "upgraded": bool(upgraded),
            "health": self._structure_health_from_config(unit_index, upgraded=upgraded),
        }

    def on_action_frame(self, state):
        if "events" not in state:
            return None

        turn_info = state.get("turnInfo", [1, 0])
        frame_turn_number = int(turn_info[1]) if len(turn_info) > 1 else 0
        events = state.get("events", {})

        watched_turret_locations = {(10, 8), (10, 6)}
        damaged_watched_turrets = self._friendly_turret_damage_by_turn.setdefault(frame_turn_number, set())

        for attack in events.get("attack", []):
            if len(attack) < 7 or int(attack[6]) != 2:
                continue
            target_location = (int(attack[1][0]), int(attack[1][1]))
            if target_location in watched_turret_locations:
                damaged_watched_turrets.add(target_location)

        for melee in events.get("melee", []):
            if len(melee) < 6 or int(melee[5]) != 2:
                continue
            target_location = (int(melee[1][0]), int(melee[1][1]))
            if target_location in watched_turret_locations:
                damaged_watched_turrets.add(target_location)

        for self_destruct in events.get("selfDestruct", []):
            if len(self_destruct) < 6 or int(self_destruct[5]) != 2:
                continue
            for location in self_destruct[1]:
                target_location = (int(location[0]), int(location[1]))
                if target_location in watched_turret_locations:
                    damaged_watched_turrets.add(target_location)

        for spawn in events.get("spawn", []):
            if len(spawn) < 4:
                continue
            owner = int(spawn[3])
            if owner != 1:
                continue
            unit_hand = self._mobile_hand(int(spawn[1]))
            if unit_hand is None:
                continue
            unit_id = spawn[2]
            if unit_id in self._friendly_spawn_seen_ids:
                continue
            self._friendly_spawn_seen_ids.add(unit_id)
            location = [int(float(spawn[0][0])), int(float(spawn[0][1]))]
            self._friendly_units[unit_id] = {
                "turn": frame_turn_number,
                "unit": unit_hand,
                "x": location[0],
                "y": location[1],
                "id": unit_id,
                "current_x": location[0],
                "current_y": location[1],
                "breached": False,
                "destroyed": False,
                "destroyed_by": None,
                "breach_x": None,
                "breach_y": None,
                "death_x": None,
                "death_y": None,
                "removed": False,
            }
            self._ensure_friendly_turn(frame_turn_number)["unit_ids"].append(unit_id)
            continue

        for spawn in events.get("spawn", []):
            if len(spawn) < 4:
                continue
            owner = int(spawn[3])
            if owner != 2:
                continue
            unit_hand = self._mobile_hand(int(spawn[1]))
            if unit_hand is None:
                continue
            unit_id = spawn[2]
            if unit_id in self._enemy_spawn_seen_ids:
                continue
            self._enemy_spawn_seen_ids.add(unit_id)
            location = [int(float(spawn[0][0])), int(float(spawn[0][1]))]
            self._enemy_units[unit_id] = {
                "turn": frame_turn_number,
                "unit": unit_hand,
                "x": location[0],
                "y": location[1],
                "id": unit_id,
                "current_x": location[0],
                "current_y": location[1],
                "path": [tuple(location)],
                "breached": False,
                "destroyed": False,
                "destroyed_by": None,
                "breach_x": None,
                "breach_y": None,
                "death_x": None,
                "death_y": None,
                "removed": False,
            }
            self._ensure_enemy_turn(frame_turn_number)["unit_ids"].append(unit_id)

        for spawn in events.get("spawn", []):
            if len(spawn) < 4:
                continue
            owner = int(spawn[3])
            if owner != 2:
                continue
            unit_type_index = int(spawn[1])
            unit_id = spawn[2]
            if self._is_stationary_type_index(unit_type_index):
                if unit_id in self._enemy_structure_spawn_seen_ids:
                    continue
                structure_type = self._structure_type_from_index(unit_type_index)
                if structure_type is None:
                    continue
                self._enemy_structure_spawn_seen_ids.add(unit_id)
                location = [int(float(spawn[0][0])), int(float(spawn[0][1]))]
                self._enemy_structures[unit_id] = {
                    "turn": frame_turn_number,
                    "unit_index": unit_type_index,
                    "type": structure_type,
                    "x": location[0],
                    "y": location[1],
                    "id": unit_id,
                    "upgraded": False,
                    "destroyed": False,
                    "removed": False,
                    "death_x": None,
                    "death_y": None,
                    "death_turn": None,
                }
                self._ensure_enemy_structure_turn(frame_turn_number)["structure_ids"].append(unit_id)
                continue
            if unit_type_index == 7:
                if unit_id in self._enemy_structure_upgrade_seen_ids:
                    continue
                self._enemy_structure_upgrade_seen_ids.add(unit_id)
                tracked_structure = self._enemy_structures.get(unit_id)
                if tracked_structure is not None:
                    tracked_structure["upgraded"] = True

        for move in events.get("move", []):
            if len(move) < 6 or int(move[5]) != 1:
                continue
            unit_id = move[4]
            tracked = self._friendly_units.get(unit_id)
            if tracked is None:
                continue
            tracked["current_x"] = int(move[1][0])
            tracked["current_y"] = int(move[1][1])

        for move in events.get("move", []):
            if len(move) < 6 or int(move[5]) != 2:
                continue
            unit_id = move[4]
            tracked = self._enemy_units.get(unit_id)
            if tracked is None:
                continue
            location = (int(move[1][0]), int(move[1][1]))
            tracked["current_x"] = location[0]
            tracked["current_y"] = location[1]
            if not tracked["path"] or tracked["path"][-1] != location:
                tracked["path"].append(location)

        pending_by_id = {}
        pending_by_location = {}

        def add_cause(target, cause):
            if cause is None:
                return
            if cause == "defense":
                target["defense"] = True
            elif cause == "interceptor":
                target["interceptor"] = True
            elif cause == "other":
                target["other"] = True
            else:
                target["unknown"] = True

        def resolve_cause(summary):
            known = int(summary.get("defense", False)) + int(summary.get("interceptor", False)) + int(summary.get("other", False))
            if known > 1:
                return "mixed"
            if summary.get("defense"):
                return "defense"
            if summary.get("interceptor"):
                return "interceptor"
            if summary.get("other"):
                return "other"
            if summary.get("unknown"):
                return "unknown"
            return None

        for attack in events.get("attack", []):
            if len(attack) < 7 or int(attack[6]) != 2:
                continue
            cause = self._destroy_cause_from_enemy_unit_type(int(attack[3]))
            target_id = attack[5]
            pending_by_id.setdefault(target_id, {})
            add_cause(pending_by_id[target_id], cause)
            location_key = (int(attack[1][0]), int(attack[1][1]))
            pending_by_location.setdefault(location_key, {})
            add_cause(pending_by_location[location_key], cause)

        for melee in events.get("melee", []):
            if len(melee) < 6 or int(melee[5]) != 2:
                continue
            cause = self._destroy_cause_from_enemy_unit_type(int(melee[3]))
            location_key = (int(melee[1][0]), int(melee[1][1]))
            pending_by_location.setdefault(location_key, {})
            add_cause(pending_by_location[location_key], cause)

        for self_destruct in events.get("selfDestruct", []):
            if len(self_destruct) < 6 or int(self_destruct[5]) != 2:
                continue
            cause = self._destroy_cause_from_enemy_unit_type(int(self_destruct[3]))
            for location in self_destruct[1]:
                location_key = (int(location[0]), int(location[1]))
                pending_by_location.setdefault(location_key, {})
                add_cause(pending_by_location[location_key], cause)

        for death in events.get("death", []):
            if len(death) < 5 or int(death[3]) != 1:
                continue
            unit_id = death[2]
            if unit_id in self._friendly_death_seen_ids:
                continue
            tracked = self._friendly_units.get(unit_id)
            if tracked is None:
                continue
            self._friendly_death_seen_ids.add(unit_id)
            location_key = (int(death[0][0]), int(death[0][1]))
            combined = {}
            if unit_id in pending_by_id:
                combined.update(pending_by_id[unit_id])
            if location_key in pending_by_location:
                for key, value in pending_by_location[location_key].items():
                    combined[key] = combined.get(key, False) or value
            tracked["destroyed"] = True
            tracked["destroyed_by"] = resolve_cause(combined) or "unknown"
            tracked["death_x"] = location_key[0]
            tracked["death_y"] = location_key[1]
            tracked["removed"] = bool(death[4])

        for death in events.get("death", []):
            if len(death) < 5 or int(death[3]) != 2:
                continue
            unit_id = death[2]
            if unit_id in self._enemy_death_seen_ids:
                continue
            tracked = self._enemy_units.get(unit_id)
            if tracked is None:
                continue
            self._enemy_death_seen_ids.add(unit_id)
            location_key = (int(death[0][0]), int(death[0][1]))
            tracked["destroyed"] = True
            tracked["death_x"] = location_key[0]
            tracked["death_y"] = location_key[1]
            tracked["removed"] = bool(death[4])

        for death in events.get("death", []):
            if len(death) < 5 or int(death[3]) != 2:
                continue
            if not self._is_stationary_type_index(int(death[1])):
                continue
            unit_id = death[2]
            if unit_id in self._enemy_structure_death_seen_ids:
                continue
            tracked = self._enemy_structures.get(unit_id)
            if tracked is None:
                continue
            self._enemy_structure_death_seen_ids.add(unit_id)
            location_key = (int(death[0][0]), int(death[0][1]))
            tracked["destroyed"] = True
            tracked["death_x"] = location_key[0]
            tracked["death_y"] = location_key[1]
            tracked["death_turn"] = frame_turn_number
            tracked["removed"] = bool(death[4])

        for breach in events.get("breach", []):
            if len(breach) < 5:
                continue
            owner_value = int(breach[4])
            if owner_value == 1:
                unit_id = breach[3]
                if unit_id not in self._friendly_breach_seen_ids:
                    tracked = self._friendly_units.get(unit_id)
                    if tracked is not None:
                        self._friendly_breach_seen_ids.add(unit_id)
                        tracked["breached"] = True
                        tracked["breach_x"] = int(breach[0][0])
                        tracked["breach_y"] = int(breach[0][1])
                continue
            if owner_value == 2:
                unit_id = breach[3]
                if unit_id not in self._enemy_breach_seen_ids:
                    tracked = self._enemy_units.get(unit_id)
                    if tracked is not None:
                        self._enemy_breach_seen_ids.add(unit_id)
                        tracked["breached"] = True
                        tracked["breach_x"] = int(breach[0][0])
                        tracked["breach_y"] = int(breach[0][1])
                continue
            key = to_index(int(breach[0][0]), int(breach[0][1]))
            if key not in self.scored_on_seen:
                self.scored_on_seen.add(key)
                self.scored_on_locations.append(Position(int(breach[0][0]), int(breach[0][1])))
        return None

    def _enemy_scout_path_counts(self, turn_number):
        turn = self._enemy_turn_lookup.get(turn_number)
        if turn is None:
            return {}

        counts = {}
        for unit_id in turn["unit_ids"]:
            tracked = self._enemy_units.get(unit_id)
            if tracked is None or tracked["unit"] != self.scout_hand:
                continue
            for location in tracked.get("path", []):
                counts[location] = counts.get(location, 0) + 1
        return counts

    def _enemy_scout_spawn_counts(self, turn_number):
        turn = self._enemy_turn_lookup.get(turn_number)
        if turn is None:
            return {}

        counts = {}
        for unit_id in turn["unit_ids"]:
            tracked = self._enemy_units.get(unit_id)
            if tracked is None or tracked["unit"] != self.scout_hand:
                continue
            location = (tracked["x"], tracked["y"])
            counts[location] = counts.get(location, 0) + 1
        return counts

    def _friendly_scout_spawn_counts(self, turn_number):
        turn = self._friendly_turn_lookup.get(turn_number)
        if turn is None:
            return {}

        counts = {}
        for unit_id in turn["unit_ids"]:
            tracked = self._friendly_units.get(unit_id)
            if tracked is None or tracked["unit"] != self.scout_hand:
                continue
            location = (tracked["x"], tracked["y"])
            counts[location] = counts.get(location, 0) + 1
        return counts

    def _primary_friendly_scout_spawn(self, turn_number):
        counts = self._friendly_scout_spawn_counts(turn_number)
        if not counts:
            return None
        best_location = None
        best_key = None
        for location, count in counts.items():
            key = (count, location[1], -abs(location[0] - 13.5), -location[0])
            if best_location is None or key > best_key:
                best_location = location
                best_key = key
        return best_location

    def _primary_enemy_scout_spawn(self, turn_number):
        counts = self._enemy_scout_spawn_counts(turn_number)
        if not counts:
            return None
        best_location = None
        best_key = None
        for location, count in counts.items():
            key = (count, location[1], -abs(location[0] - 13.5), -location[0])
            if best_location is None or key > best_key:
                best_location = location
                best_key = key
        return list(best_location)

    def _enemy_edge_spawn_sets(self, game_state):
        return {
            "left": {
                (int(location[0]), int(location[1]))
                for location in game_state.game_map.get_edge_locations(game_state.game_map.TOP_LEFT)
            },
            "right": {
                (int(location[0]), int(location[1]))
                for location in game_state.game_map.get_edge_locations(game_state.game_map.TOP_RIGHT)
            },
        }

    def _enemy_edge_name(self, game_state, location, edge_sets=None):
        if location is None:
            return None
        if edge_sets is None:
            edge_sets = self._enemy_edge_spawn_sets(game_state)
        location_key = (int(location[0]), int(location[1]))
        if location_key in edge_sets["left"]:
            return "left"
        if location_key in edge_sets["right"]:
            return "right"
        return None

    def _predicted_alternating_enemy_edge(self, game_state):
        current_turn_number = int(game_state.turn_number)
        if current_turn_number < 2:
            return None

        edge_sets = self._enemy_edge_spawn_sets(game_state)
        observed_edges = []
        for turn_number in range(current_turn_number):
            spawn = self._primary_enemy_scout_spawn(turn_number)
            edge = self._enemy_edge_name(game_state, spawn, edge_sets=edge_sets)
            if edge not in {"left", "right"}:
                return None
            observed_edges.append(edge)

        if len(observed_edges) < 2:
            return None

        for index in range(1, len(observed_edges)):
            if observed_edges[index] == observed_edges[index - 1]:
                return None

        return "right" if observed_edges[-1] == "left" else "left"

    def _distance_sq(self, a, b):
        dx = float(a[0] - b[0])
        dy = float(a[1] - b[1])
        return (dx * dx) + (dy * dy)

    def _enemy_compute_time_ms(self, game_state):
        raw_time = float(getattr(game_state, "enemy_time", 0.0) or 0.0)
        if raw_time <= 0.0:
            return 0.0
        # Engine time may be reported in either seconds or milliseconds.
        if raw_time <= 5.0:
            return raw_time * 1000.0
        return raw_time

    def _enemy_spawn_matches(self, turn_number, location):
        spawn = self._primary_enemy_scout_spawn(turn_number)
        if spawn is None:
            return False
        return (int(spawn[0]), int(spawn[1])) == (int(location[0]), int(location[1]))

    def _spawn_missing_turrets(self, game_state, locations):
        spawned = []
        for location in locations:
            normalized = [int(location[0]), int(location[1])]
            if self._structure_at(game_state, normalized, self.turret_hand) is not None:
                continue
            if not game_state.can_spawn(self.turret_hand, normalized):
                continue
            if game_state.attempt_spawn(self.turret_hand, normalized):
                spawned.append(list(normalized))
        return spawned

    def _upgrade_turrets_in_order(self, game_state, locations):
        upgraded = []
        for location in locations:
            normalized = [int(location[0]), int(location[1])]
            turret = self._structure_at(game_state, normalized, self.turret_hand)
            if turret is None or turret.upgraded:
                continue
            if game_state.attempt_upgrade(normalized):
                upgraded.append(list(normalized))
        return upgraded

    def _mirror_locations_horizontally(self, locations, arena_size=28):
        return [[int(arena_size) - 1 - int(location[0]), int(location[1])] for location in locations]

    def _hardcoded_turret_sequence_orientation(self, current_turn_number):
        current_turn_number = int(current_turn_number)
        if current_turn_number < 2 or current_turn_number > 7:
            return None

        default_orientation = (
            self._enemy_spawn_matches(0, [12, 26])
            and self._enemy_spawn_matches(1, [15, 26])
            and float(self._enemy_compute_ms_by_turn.get(0, 999999.0)) < 12.0
            and float(self._enemy_compute_ms_by_turn.get(1, 999999.0)) < 12.0
        )
        mirrored_orientation = (
            self._enemy_spawn_matches(0, [15, 26])
            and self._enemy_spawn_matches(1, [12, 26])
            and float(self._enemy_compute_ms_by_turn.get(0, 999999.0)) < 12.0
            and float(self._enemy_compute_ms_by_turn.get(1, 999999.0)) < 12.0
        )
        if default_orientation:
            orientation = "default"
        elif mirrored_orientation:
            orientation = "mirrored"
        else:
            return None

        required_chain = {
            3: [(2, [12, 26])],
            4: [(2, [12, 26]), (3, [15, 26])],
            5: [(2, [12, 26]), (3, [15, 26]), (4, [12, 26])],
            6: [(2, [12, 26]), (3, [15, 26]), (4, [12, 26]), (5, [15, 26])],
            7: [(2, [12, 26]), (3, [15, 26]), (4, [12, 26]), (5, [15, 26]), (6, [12, 26])],
        }
        if orientation == "mirrored":
            required_chain = {
                turn_number: [
                    (required_turn, self._mirror_locations_horizontally([required_location])[0])
                    for required_turn, required_location in required_locations
                ]
                for turn_number, required_locations in required_chain.items()
            }
        for required_turn, required_location in required_chain.get(current_turn_number, []):
            if not self._enemy_spawn_matches(required_turn, required_location):
                return None
        return orientation

    def _execute_hardcoded_turret_sequence(self, game_state):
        current_turn = int(game_state.turn_number)
        orientation = self._hardcoded_turret_sequence_orientation(current_turn)
        if orientation is None:
            return {
                "triggered": False,
                "summary": None,
            }

        turn2_group = [[23, 13], [23, 12], [24, 12]]
        turn3_group = [[3, 12], [4, 12], [4, 13]]
        turn2_upgrade_targets = [[23, 12], [24, 12]]
        turn3_upgrade_targets = [[4, 12], [3, 12], [4, 13]]
        turn7_fallback = [[1, 13], [0, 13]]
        if orientation == "mirrored":
            turn2_group = self._mirror_locations_horizontally(turn2_group)
            turn3_group = self._mirror_locations_horizontally(turn3_group)
            turn2_upgrade_targets = self._mirror_locations_horizontally(turn2_upgrade_targets)
            turn3_upgrade_targets = self._mirror_locations_horizontally(turn3_upgrade_targets)
            turn7_fallback = self._mirror_locations_horizontally(turn7_fallback)
        spawned = []
        upgraded = []

        if current_turn == 2:
            spawned = self._spawn_missing_turrets(game_state, turn2_group)
        elif current_turn == 3:
            spawned = self._spawn_missing_turrets(game_state, turn3_group)
        elif current_turn == 4:
            spawned = self._spawn_missing_turrets(game_state, turn2_group)
            upgraded = self._upgrade_turrets_in_order(game_state, turn2_upgrade_targets[:1])
        elif current_turn == 5:
            spawned = self._spawn_missing_turrets(game_state, turn3_group)
            upgraded = self._upgrade_turrets_in_order(game_state, turn3_upgrade_targets[:2])
        elif current_turn == 6:
            spawned = self._spawn_missing_turrets(game_state, turn2_group)
            upgraded = self._upgrade_turrets_in_order(game_state, turn2_upgrade_targets)
        elif current_turn == 7:
            spawned = self._spawn_missing_turrets(game_state, turn3_group)
            upgraded = self._upgrade_turrets_in_order(game_state, turn3_upgrade_targets)
            final_upgrade_target = turn3_upgrade_targets[2]
            final_target_turret = self._structure_at(game_state, final_upgrade_target, self.turret_hand)
            if final_target_turret is None or not final_target_turret.upgraded:
                spawned.extend(self._spawn_missing_turrets(game_state, turn7_fallback))

        return {
            "triggered": True,
            "spawned": spawned,
            "upgraded": upgraded,
            "summary": (
                f"hardcoded_turret_sequence_t{current_turn} orientation={orientation} "
                f"spawned={spawned} upgraded={upgraded}"
            ),
        }

    def _historical_enemy_scout_trajectory_data(self, max_turn_number):
        path_counts = {}
        spawn_locations = set()
        allowed_on_path_tiles = set()

        for turn in self._enemy_turn_history:
            turn_number = int(turn.get("turn", -1))
            if turn_number < 0 or turn_number > int(max_turn_number):
                continue

            for unit_id in turn.get("unit_ids", []):
                tracked = self._enemy_units.get(unit_id)
                if tracked is None or tracked.get("unit") != self.scout_hand:
                    continue

                spawn_locations.add((int(tracked["x"]), int(tracked["y"])))
                path = tracked.get("path", [])
                if not path:
                    continue

                for location in path:
                    location_tuple = (int(location[0]), int(location[1]))
                    path_counts[location_tuple] = path_counts.get(location_tuple, 0) + 1

                end_location = (int(path[-1][0]), int(path[-1][1]))
                if end_location in REACTIVE_EDGE_PATH_TURRET_TILES:
                    allowed_on_path_tiles.add(end_location)

        return path_counts, spawn_locations, allowed_on_path_tiles

    def _reactive_on_path_tiles_for_path_counts(self, path_counts):
        if not path_counts:
            return set()
        return {
            (int(location[0]), int(location[1]))
            for location in path_counts.keys()
            if (int(location[0]), int(location[1])) in REACTIVE_EDGE_PATH_TURRET_TILES
        }

    def _all_low_compute_enemy_trajectory_data(self, game_state, current_turn_number, predicted_edge=None):
        current_turn_number = int(current_turn_number)
        last_enemy_turn = current_turn_number - 1
        if last_enemy_turn < 0:
            return None

        edge_sets = None
        if predicted_edge in {"left", "right"}:
            edge_sets = self._enemy_edge_spawn_sets(game_state)

        path_counts = {}
        spawn_locations = set()
        observed_turns = []
        for turn_number in range(0, last_enemy_turn + 1):
            compute_ms = self._enemy_compute_ms_by_turn.get(turn_number)
            if compute_ms is None or float(compute_ms) >= self.strict_enemy_compute_ms_threshold:
                return None

            spawn_counts = self._enemy_scout_spawn_counts(turn_number)
            if not spawn_counts:
                return None

            if predicted_edge in {"left", "right"}:
                primary_spawn = self._primary_enemy_scout_spawn(turn_number)
                if (
                    self._enemy_edge_name(game_state, primary_spawn, edge_sets=edge_sets)
                    != predicted_edge
                ):
                    continue

            turn_path_counts = self._enemy_scout_path_counts(turn_number)
            if not turn_path_counts:
                return None

            observed_turns.append(turn_number)
            for location in spawn_counts.keys():
                spawn_locations.add((int(location[0]), int(location[1])))
            for location, count in turn_path_counts.items():
                location_key = (int(location[0]), int(location[1]))
                path_counts[location_key] = path_counts.get(location_key, 0) + int(count)

        if not observed_turns or not spawn_locations or not path_counts:
            return None

        return {
            "turns": observed_turns,
            "path_counts": path_counts,
            "spawn_locations": spawn_locations,
            "allow_on_path_tiles": self._reactive_on_path_tiles_for_path_counts(path_counts),
        }

    def _previous_low_compute_enemy_trajectory_data(self, game_state, current_turn_number, predicted_edge=None):
        current_turn_number = int(current_turn_number)
        last_enemy_turn = current_turn_number - 1
        if last_enemy_turn < 0:
            return None

        compute_ms = self._enemy_compute_ms_by_turn.get(last_enemy_turn)
        if compute_ms is None or float(compute_ms) >= self.strict_enemy_compute_ms_threshold:
            return None

        spawn_counts = self._enemy_scout_spawn_counts(last_enemy_turn)
        if not spawn_counts:
            return None

        if predicted_edge in {"left", "right"}:
            primary_spawn = self._primary_enemy_scout_spawn(last_enemy_turn)
            if self._enemy_edge_name(game_state, primary_spawn) != predicted_edge:
                return None

        turn_path_counts = self._enemy_scout_path_counts(last_enemy_turn)
        if not turn_path_counts:
            return None

        return {
            "turns": [last_enemy_turn],
            "path_counts": {
                (int(location[0]), int(location[1])): int(count)
                for location, count in turn_path_counts.items()
            },
            "spawn_locations": {
                (int(location[0]), int(location[1]))
                for location in spawn_counts.keys()
            },
            "allow_on_path_tiles": self._reactive_on_path_tiles_for_path_counts(turn_path_counts),
            "mode": "previous-turn",
        }

    def _manhattan_distance(self, a, b):
        return abs(int(a[0]) - int(b[0])) + abs(int(a[1]) - int(b[1]))

    def _distance_from_corner_column(self, x, arena_size):
        return min(int(x), int(arena_size) - 1 - int(x))

    def _upgrade_existing_turrets_near_trajectory(
        self,
        game_state,
        path_counts,
        allow_on_path_tiles=None,
        prefer_healthiest=False,
        max_upgrades=None,
    ):
        if not path_counts:
            return []

        path_tiles = {(int(location[0]), int(location[1])) for location in path_counts.keys()}
        allow_on_path_tiles = {
            (int(location[0]), int(location[1]))
            for location in (allow_on_path_tiles or set())
        }

        candidates = []
        for x in range(game_state.ARENA_SIZE):
            for y in range(game_state.HALF_ARENA):
                turret = self._structure_at(game_state, [x, y], self.turret_hand)
                if turret is None or turret.upgraded:
                    continue

                location = (x, y)
                min_distance = min(self._manhattan_distance(location, path_tile) for path_tile in path_tiles)
                if min_distance > 1:
                    continue
                if min_distance == 0 and location not in allow_on_path_tiles:
                    continue

                candidates.append(
                    {
                        "location": [x, y],
                        "health": float(getattr(turret, "health", 0.0) or 0.0),
                        "distance_from_corner": self._distance_from_corner_column(x, game_state.ARENA_SIZE),
                    }
                )

        if prefer_healthiest:
            candidates.sort(
                key=lambda item: (
                    -item["health"],
                    -item["distance_from_corner"],
                    item["location"][1],
                    -abs(item["location"][0] - 13.5),
                )
            )
        else:
            candidates.sort(
                key=lambda item: (
                    item["location"][1],
                    abs(item["location"][0] - 13.5),
                    item["location"][0],
                )
            )

        upgraded = []
        for candidate in candidates:
            location = candidate["location"]
            if game_state.attempt_upgrade(location):
                upgraded.append(list(location))
                if max_upgrades is not None and len(upgraded) >= int(max_upgrades):
                    break
        return upgraded

    def _enemy_spawn_pattern_is_concentrated(self, current_turn_number, window_size=4):
        current_turn_number = int(current_turn_number)
        window_size = max(1, int(window_size))
        if current_turn_number < window_size:
            return False, set()

        start_turn = current_turn_number - window_size
        recent_spawns = []
        distinct_spawns = set()
        for turn_number in range(start_turn, current_turn_number):
            spawn = self._primary_enemy_scout_spawn(turn_number)
            if spawn is None:
                return False, set()
            spawn_tuple = (int(spawn[0]), int(spawn[1]))
            recent_spawns.append(spawn_tuple)
            distinct_spawns.add(spawn_tuple)

        if not recent_spawns or len(distinct_spawns) > 2:
            return False, distinct_spawns
        return True, distinct_spawns

    def _count_affordable_turrets(self, game_state):
        if self.turret_cost <= 0:
            return 0
        return int(game_state.get_resource(game_state.SP) // self.turret_cost)

    def _structure_at(self, game_state, location, unit_type):
        unit = game_state.contains_stationary_unit(location)
        if not unit:
            return None
        if unit.player_index != 0 or unit.unit_type != unit_type:
            return None
        return unit

    def _has_priority_mid_turret_pair(self, game_state):
        return (
            self._structure_at(game_state, [10, 7], self.turret_hand) is not None
            and self._structure_at(game_state, [10, 5], self.turret_hand) is not None
        )

    def _should_skip_legacy_mid_turret(self, game_state, location):
        location_tuple = (int(location[0]), int(location[1]))
        if location_tuple not in {(10, 6), (10, 8)}:
            return False
        return self._has_priority_mid_turret_pair(game_state)

    def _restore_core_defenses(self, game_state):
        support_locations = [[8, 6], [9, 6], [8, 7], [9, 7]]
        turret_locations = [[7, 8], [10, 8]]
        rebuilt_supports = []
        upgraded_supports = []
        rebuilt_turrets = []

        for location in support_locations:
            support = self._structure_at(game_state, location, self.support_hand)
            if support is None and game_state.can_spawn(self.support_hand, location):
                if game_state.attempt_spawn(self.support_hand, location):
                    rebuilt_supports.append(list(location))
                support = self._structure_at(game_state, location, self.support_hand)
            if support is not None and not support.upgraded:
                if game_state.attempt_upgrade(location):
                    upgraded_supports.append(list(location))

        for location in turret_locations:
            if self._should_skip_legacy_mid_turret(game_state, location):
                continue
            if self._structure_at(game_state, location, self.turret_hand) is None and game_state.can_spawn(self.turret_hand, location):
                if game_state.attempt_spawn(self.turret_hand, location):
                    rebuilt_turrets.append(list(location))

        return rebuilt_supports, upgraded_supports, rebuilt_turrets

    def _previous_turn_edge_breach_turrets(self, game_state):
        side_priority_locations = {
            (0, 13): ([0, 13], [1, 12], [3, 13]),
            (27, 13): ([27, 13], [26, 12], [24, 13]),
        }
        previous_turn = self._enemy_turn_lookup.get(game_state.turn_number - 1)
        if previous_turn is None:
            return []

        breached_targets = set()
        for unit_id in previous_turn["unit_ids"]:
            tracked = self._enemy_units.get(unit_id)
            if tracked is None or not tracked.get("breached"):
                continue
            breach_location = (tracked.get("breach_x"), tracked.get("breach_y"))
            if breach_location in {(0, 13), (27, 13)}:
                breached_targets.add(breach_location)

        placed_turrets = []
        for breach_location, priority_locations in side_priority_locations.items():
            if breach_location not in breached_targets:
                continue
            for location in priority_locations:
                if self._structure_at(game_state, location, self.turret_hand) is not None:
                    continue
                if game_state.can_spawn(self.turret_hand, location):
                    if game_state.attempt_spawn(self.turret_hand, location):
                        placed_turrets.append(list(location))

        return placed_turrets

    def _previous_turn_dual_turret_damage_priority(self, game_state):
        if int(game_state.turn_number) < 1:
            return {
                "triggered": False,
                "damaged_targets": [],
                "spawned": [],
            }

        previous_turn_number = int(game_state.turn_number) - 1
        damaged_locations = self._friendly_turret_damage_by_turn.get(previous_turn_number, set())
        required_locations = {(10, 8), (10, 6)}
        if not required_locations.issubset(damaged_locations):
            return {
                "triggered": False,
                "damaged_targets": sorted([list(location) for location in damaged_locations]),
                "spawned": [],
            }

        spawned = []
        priority_locations = [[10, 7], [10, 5]]
        for location in priority_locations:
            if self._structure_at(game_state, location, self.turret_hand) is not None:
                continue
            if game_state.can_spawn(self.turret_hand, location):
                if game_state.attempt_spawn(self.turret_hand, location):
                    spawned.append(list(location))

        return {
            "triggered": True,
            "damaged_targets": [[10, 6], [10, 8]],
            "spawned": spawned,
        }

    def _previous_enemy_turn_had_no_mobile_deployments(self, game_state):
        previous_turn_number = int(game_state.turn_number) - 1
        if previous_turn_number < 0:
            return False
        previous_turn = self._enemy_turn_lookup.get(previous_turn_number)
        if previous_turn is None:
            return False
        return len(previous_turn.get("unit_ids", [])) == 0

    def _our_edge_locations(self, game_state):
        return {
            (int(location[0]), int(location[1]))
            for location in (
                game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)
                + game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)
            )
        }

    def _our_edge_spawn_sets(self, game_state):
        return {
            "left": {
                (int(location[0]), int(location[1]))
                for location in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)
            },
            "right": {
                (int(location[0]), int(location[1]))
                for location in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)
            },
        }

    def _disallowed_scout_spawn_locations(self, game_state):
        right_edge_locations = game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)
        return {
            (int(location[0]), int(location[1]))
            for location in right_edge_locations[-RIGHT_EDGE_TOP_SCOUT_EXCLUSION_COUNT:]
        }

    def _is_allowed_scout_spawn(self, game_state, location, disallowed_spawns=None):
        if disallowed_spawns is None:
            disallowed_spawns = self._disallowed_scout_spawn_locations(game_state)
        return (int(location[0]), int(location[1])) not in disallowed_spawns

    def _our_edge_name(self, game_state, location, edge_sets=None):
        if location is None:
            return None
        if edge_sets is None:
            edge_sets = self._our_edge_spawn_sets(game_state)
        location_key = (int(location[0]), int(location[1]))
        if location_key in edge_sets["left"]:
            return "left"
        if location_key in edge_sets["right"]:
            return "right"
        return None

    def _candidate_selection_key(self, candidate):
        spawn = candidate["spawn"]
        return (
            float(candidate["breaches"]),
            float(candidate["score"]),
            -int(spawn[1]),
            -abs(int(spawn[0]) - 13.5),
            -int(spawn[0]),
        )

    def _primary_enemy_scout_end_on_our_edge(self, turn_number, game_state):
        turn = self._enemy_turn_lookup.get(int(turn_number))
        if turn is None:
            return None

        our_edge_locations = self._our_edge_locations(game_state)
        if not our_edge_locations:
            return None

        end_counts = {}
        for unit_id in turn.get("unit_ids", []):
            tracked = self._enemy_units.get(unit_id)
            if tracked is None or tracked.get("unit") != self.scout_hand:
                continue
            path = tracked.get("path", [])
            if path:
                end_location = (int(path[-1][0]), int(path[-1][1]))
            elif tracked.get("death_x") is not None and tracked.get("death_y") is not None:
                end_location = (int(tracked["death_x"]), int(tracked["death_y"]))
            elif tracked.get("breach_x") is not None and tracked.get("breach_y") is not None:
                end_location = (int(tracked["breach_x"]), int(tracked["breach_y"]))
            else:
                end_location = (int(tracked["current_x"]), int(tracked["current_y"]))

            if end_location not in our_edge_locations:
                continue
            end_counts[end_location] = end_counts.get(end_location, 0) + 1

        if not end_counts:
            return None

        best_location = None
        best_key = None
        for location, count in end_counts.items():
            key = (count, location[1], -abs(location[0] - 13.5), -location[0])
            if best_location is None or key > best_key:
                best_location = location
                best_key = key
        return [int(best_location[0]), int(best_location[1])]

    def _repeated_enemy_scout_edge_end_first_two_turns(self, game_state):
        if int(game_state.turn_number) < 2:
            return None

        first_turn_end = self._primary_enemy_scout_end_on_our_edge(0, game_state)
        second_turn_end = self._primary_enemy_scout_end_on_our_edge(1, game_state)
        if first_turn_end is None or second_turn_end is None:
            return None
        if tuple(first_turn_end) != tuple(second_turn_end):
            return None
        return [int(first_turn_end[0]), int(first_turn_end[1])]

    def _fortify_repeated_enemy_edge_end_turn2(self, game_state):
        if int(game_state.turn_number) != 2:
            return {
                "triggered": False,
                "end_position": None,
                "upgraded_existing": [],
                "spawned": [],
                "upgraded_spawned": [],
            }

        repeated_end = self._repeated_enemy_scout_edge_end_first_two_turns(game_state)
        if repeated_end is None:
            return {
                "triggered": False,
                "end_position": None,
                "upgraded_existing": [],
                "spawned": [],
                "upgraded_spawned": [],
            }

        x, y = int(repeated_end[0]), int(repeated_end[1])
        offsets = [
            (0, -1),
            (-1, 0),
            (1, 0),
            (-1, -1),
            (1, -1),
            (0, -2),
            (-2, 0),
            (2, 0),
        ]

        candidate_locations = []
        seen = set()
        for dx, dy in offsets:
            candidate = [x + dx, y + dy]
            key = (int(candidate[0]), int(candidate[1]))
            if key in seen:
                continue
            seen.add(key)
            if not game_state.game_map.in_arena_bounds(candidate):
                continue
            if int(candidate[1]) >= int(game_state.HALF_ARENA):
                continue
            candidate_locations.append(candidate)

        upgraded_existing = []
        for location in candidate_locations:
            turret = self._structure_at(game_state, location, self.turret_hand)
            if turret is None or turret.upgraded:
                continue
            if game_state.attempt_upgrade(location):
                upgraded_existing.append(list(location))

        spawned = []
        upgraded_spawned = []
        for location in candidate_locations:
            if self._structure_at(game_state, location, self.turret_hand) is not None:
                continue
            if not game_state.can_spawn(self.turret_hand, location):
                continue
            if not game_state.attempt_spawn(self.turret_hand, location):
                continue

            spawned.append(list(location))

            # Prefer stronger local defense by upgrading each newly placed turret immediately.
            if game_state.attempt_upgrade(location):
                upgraded_spawned.append(list(location))

        return {
            "triggered": True,
            "end_position": [x, y],
            "upgraded_existing": upgraded_existing,
            "spawned": spawned,
            "upgraded_spawned": upgraded_spawned,
        }

    def _add_passive_turn_supports(self, game_state):
        if not self._previous_enemy_turn_had_no_mobile_deployments(game_state):
            return {
                "triggered": False,
                "spawned": [],
                "upgraded": [],
            }

        spawned = []
        upgraded = []
        target_locations = [[7, 6], [8, 5]]

        for location in target_locations:
            support = self._structure_at(game_state, location, self.support_hand)
            if support is None and game_state.can_spawn(self.support_hand, location):
                if game_state.attempt_spawn(self.support_hand, location):
                    spawned.append(list(location))
                support = self._structure_at(game_state, location, self.support_hand)

            if support is not None and not support.upgraded:
                if game_state.attempt_upgrade(location):
                    upgraded.append(list(location))

        return {
            "triggered": True,
            "spawned": spawned,
            "upgraded": upgraded,
        }

    def _path_counts_from_path(self, path, unit_count):
        counts = {}
        if not path:
            return counts
        multiplier = max(1, int(unit_count))
        for location in path:
            location_tuple = (int(location[0]), int(location[1]))
            counts[location_tuple] = counts.get(location_tuple, 0) + multiplier
        return counts

    def _record_enemy_path_prediction(self, enemy_turn_number, spawn_location, path_counts, summary=None):
        if enemy_turn_number is None or not path_counts:
            return
        normalized_counts = {
            (int(location[0]), int(location[1])): int(count)
            for location, count in path_counts.items()
        }
        self._predicted_enemy_scout_paths[int(enemy_turn_number)] = {
            "spawn": None if spawn_location is None else [int(spawn_location[0]), int(spawn_location[1])],
            "path_counts": normalized_counts,
            "summary": summary,
        }

    def _path_prediction_matches(self, predicted_path_counts, actual_path_counts, min_actual_overlap=0.6):
        if not predicted_path_counts or not actual_path_counts:
            return False

        predicted_tiles = set(predicted_path_counts.keys())
        actual_tiles = set(actual_path_counts.keys())
        if not predicted_tiles or not actual_tiles:
            return False

        overlap = predicted_tiles.intersection(actual_tiles)
        if not overlap:
            return False

        actual_overlap_ratio = float(len(overlap)) / float(len(actual_tiles))
        return actual_overlap_ratio >= float(min_actual_overlap)

    def _adjacent_locations(self, location):
        x, y = int(location[0]), int(location[1])
        return [
            [x, y + 1],
            [x, y - 1],
            [x + 1, y],
            [x - 1, y],
        ]

    def _reactive_turret_window_limit_violated(self, game_state, turret_locations):
        tracked_rows = {12, 13}
        occupied = set()

        for x in range(game_state.ARENA_SIZE):
            for y in tracked_rows:
                structure = self._structure_at(game_state, [x, y], self.turret_hand)
                if structure is not None:
                    occupied.add((x, y))

        for location in turret_locations:
            x, y = int(location[0]), int(location[1])
            if y in tracked_rows:
                occupied.add((x, y))

        for start_col in range(game_state.ARENA_SIZE - 2):
            turret_count = 0
            for x in range(start_col, start_col + 3):
                for y in tracked_rows:
                    if (x, y) in occupied:
                        turret_count += 1
            if turret_count > 3:
                return True

        return False

    def _can_add_reactive_turret_location(self, game_state, turret_locations, candidate, ignore_window_cap=False):
        occupied = set()

        for x in range(game_state.ARENA_SIZE):
            for y in (12, 13):
                if self._structure_at(game_state, [x, y], self.turret_hand) is not None:
                    occupied.add((x, y))

        for location in turret_locations:
            occupied.add((int(location[0]), int(location[1])))

        occupied.add((int(candidate[0]), int(candidate[1])))

        forbidden_clusters = [
            (
                {(23, 13), (24, 12), (26, 13), (27, 13)},
                {(24, 13), (25, 13), (25, 12), (26, 12)},
            ),
            (
                {(0, 13), (1, 13), (3, 12), (4, 13)},
                {(1, 12), (2, 12), (2, 13), (3, 13)},
            ),
        ]

        for required_positions, blocked_positions in forbidden_clusters:
            if required_positions.issubset(occupied) and occupied.intersection(blocked_positions):
                return False

        if self._reactive_turret_window_limit_violated(game_state, list(turret_locations) + [list(candidate)]):
            return False
        return True

    def _normalize_turret_locations(self, game_state, turret_locations, ignore_window_cap=False):
        selected = []
        for location in turret_locations:
            if self._can_add_reactive_turret_location(game_state, selected, location, ignore_window_cap=ignore_window_cap):
                selected.append([int(location[0]), int(location[1])])
        selected_set = {tuple(location) for location in selected}

        replacement_rules = [
            (
                {(1, 12), (2, 13)},
                [[2, 13], [0, 13]],
            ),
            (
                {(25, 13), (26, 12)},
                [[25, 13], [27, 13]],
            ),
        ]

        changed = True
        while changed:
            changed = False
            for forbidden_pair, replacement_pair in replacement_rules:
                if not forbidden_pair.issubset(selected_set):
                    continue

                selected = [location for location in selected if tuple(location) not in forbidden_pair]
                selected_set = {tuple(location) for location in selected}

                for replacement in replacement_pair:
                    replacement_key = tuple(replacement)
                    if replacement_key in selected_set:
                        continue
                    if not game_state.can_spawn(self.turret_hand, replacement):
                        continue
                    if not self._can_add_reactive_turret_location(game_state, selected, replacement, ignore_window_cap=ignore_window_cap):
                        continue
                    selected.append(list(replacement))
                    selected_set.add(replacement_key)

                changed = True
                break

        return selected

    def _is_reactive_turret_location_allowed(self, location, ignore_row_constraint=False):
        if ignore_row_constraint:
            return True
        return int(location[1]) >= 12

    def _choose_reactive_turret_locations_for_path_counts(
        self,
        game_state,
        path_counts,
        max_turrets=4,
        allow_on_path_tiles=None,
        ignore_reactive_constraints=False,
    ):
        if not path_counts:
            return [], "no path data"
        if self.turret_cost <= 0:
            return [], "turret cost unavailable"

        affordable = self._count_affordable_turrets(game_state)
        target_count = min(max_turrets, affordable)
        if target_count <= 0:
            return [], "cannot afford any turrets"

        range_sq = self.turret_range * self.turret_range
        candidates = []
        path_tiles = set(path_counts.keys())
        allow_on_path_tiles = {
            (int(location[0]), int(location[1]))
            for location in (allow_on_path_tiles or set())
        }
        candidate_locations = set()
        for path_location in path_tiles:
            for adjacent in self._adjacent_locations(path_location):
                adjacent_tuple = (int(adjacent[0]), int(adjacent[1]))
                if adjacent_tuple in path_tiles and adjacent_tuple not in allow_on_path_tiles:
                    continue
                if not game_state.game_map.in_arena_bounds(adjacent):
                    continue
                candidate_locations.add(adjacent_tuple)

        for allowed_location in allow_on_path_tiles:
            if allowed_location in path_tiles:
                candidate_locations.add((int(allowed_location[0]), int(allowed_location[1])))

        for location in candidate_locations:
            candidate = [location[0], location[1]]
            if candidate[1] >= game_state.HALF_ARENA:
                continue
            if not self._is_reactive_turret_location_allowed(candidate, ignore_row_constraint=ignore_reactive_constraints):
                continue
            if not game_state.can_spawn(self.turret_hand, candidate):
                continue

            covered = {
                path_location: count
                for path_location, count in path_counts.items()
                if self._distance_sq(candidate, path_location) <= range_sq + 1e-9
            }
            if not covered:
                continue

            weighted_coverage = sum(covered.values())
            avg_distance = sum((self._distance_sq(candidate, p) ** 0.5) * c for p, c in covered.items()) / weighted_coverage
            candidates.append(
                {
                    "location": candidate,
                    "covered": covered,
                    "weighted_coverage": weighted_coverage,
                    "avg_distance": avg_distance,
                }
            )

        if not candidates:
            return [], "no legal turret spots cover the target path"

        selected = []
        selected_set = set()
        while len(selected) < target_count:
            best_candidate = None
            best_key = None

            for candidate in candidates:
                location_tuple = tuple(candidate["location"])
                if location_tuple in selected_set:
                    continue
                if not self._can_add_reactive_turret_location(
                    game_state,
                    selected,
                    candidate["location"],
                    ignore_window_cap=ignore_reactive_constraints,
                ):
                    continue
                key = (
                    candidate["weighted_coverage"],
                    -candidate["avg_distance"],
                    candidate["location"][1],
                    -abs(candidate["location"][0] - 13.5),
                )
                if best_candidate is None or key > best_key:
                    best_candidate = candidate
                    best_key = key

            if best_candidate is None:
                break

            selected.append(best_candidate["location"])
            selected_set.add(tuple(best_candidate["location"]))

        if len(selected) < target_count:
            if not selected:
                return selected, "no reactive candidates were selected"
            return selected, f"only {len(selected)} legal reactive spots were available"

        return self._normalize_turret_locations(
            game_state,
            selected,
            ignore_window_cap=ignore_reactive_constraints,
        ), None

    def _fill_turret_locations(self, game_state, turret_locations, target_count, ignore_reactive_constraints=False):
        selected = self._normalize_turret_locations(
            game_state,
            turret_locations,
            ignore_window_cap=ignore_reactive_constraints,
        )
        selected_set = {tuple(location) for location in selected}
        if len(selected) >= target_count:
            return selected[:target_count]

        selected = self._fill_turret_locations_by_column_spacing(
            game_state,
            selected,
            target_count,
            ignore_reactive_constraints=ignore_reactive_constraints,
        )
        selected_set = {tuple(location) for location in selected}
        if len(selected) >= target_count:
            return selected[:target_count]

        fallback_candidates = [
            [2, 13],
            [25, 13],
            [5, 12],
            [22, 12],
        ]

        for candidate in fallback_candidates:
            location_key = tuple(candidate)
            if location_key in selected_set:
                continue
            if not self._is_reactive_turret_location_allowed(candidate, ignore_row_constraint=ignore_reactive_constraints):
                continue
            if not game_state.can_spawn(self.turret_hand, candidate):
                continue
            updated_selected = self._normalize_turret_locations(
                game_state,
                selected + [candidate],
                ignore_window_cap=ignore_reactive_constraints,
            )
            if len(updated_selected) <= len(selected):
                continue
            selected = updated_selected
            selected_set = {tuple(location) for location in selected}
            if len(selected) >= target_count:
                return selected

        for location in game_state.game_map:
            candidate = [location[0], location[1]]
            location_key = tuple(candidate)
            if candidate[1] >= game_state.HALF_ARENA:
                continue
            if not self._is_reactive_turret_location_allowed(candidate, ignore_row_constraint=ignore_reactive_constraints):
                continue
            if location_key in selected_set:
                continue
            if not game_state.can_spawn(self.turret_hand, candidate):
                continue
            updated_selected = self._normalize_turret_locations(
                game_state,
                selected + [candidate],
                ignore_window_cap=ignore_reactive_constraints,
            )
            if len(updated_selected) <= len(selected):
                continue
            selected = updated_selected
            selected_set = {tuple(location) for location in selected}
            if len(selected) >= target_count:
                break

        return selected

    def _fill_turret_locations_by_column_spacing(self, game_state, turret_locations, target_count, ignore_reactive_constraints=False):
        tracked_rows = (12, 13)
        selected = self._normalize_turret_locations(
            game_state,
            turret_locations,
            ignore_window_cap=ignore_reactive_constraints,
        )
        selected_set = {tuple(location) for location in selected}

        occupied = set(selected_set)
        for x in range(game_state.ARENA_SIZE):
            for y in tracked_rows:
                if self._structure_at(game_state, [x, y], self.turret_hand) is not None:
                    occupied.add((x, y))

        occupied_columns = {location[0] for location in occupied}

        while len(selected) < target_count:
            best_candidate = None
            best_key = None

            for x in range(game_state.ARENA_SIZE):
                if occupied_columns:
                    nearest_column_distance = min(abs(x - occupied_x) for occupied_x in occupied_columns)
                else:
                    nearest_column_distance = game_state.ARENA_SIZE

                for y in tracked_rows:
                    candidate = [x, y]
                    location_key = (x, y)
                    if location_key in selected_set:
                        continue
                    if not self._is_reactive_turret_location_allowed(candidate, ignore_row_constraint=ignore_reactive_constraints):
                        continue
                    if not game_state.can_spawn(self.turret_hand, candidate):
                        continue
                    if not self._can_add_reactive_turret_location(
                        game_state,
                        selected,
                        candidate,
                        ignore_window_cap=ignore_reactive_constraints,
                    ):
                        continue

                    key = (
                        nearest_column_distance,
                        y,
                        -abs(x - 13.5),
                    )
                    if best_candidate is None or key > best_key:
                        best_candidate = candidate
                        best_key = key

            if best_candidate is None:
                break

            selected.append(best_candidate)
            selected_set.add((best_candidate[0], best_candidate[1]))
            occupied.add((best_candidate[0], best_candidate[1]))
            occupied_columns.add(best_candidate[0])

        return selected

    def _choose_reactive_turret_locations(self, game_state, enemy_turn_number, max_turrets=4):
        path_counts = self._enemy_scout_path_counts(enemy_turn_number)
        if not path_counts:
            return [], "no enemy scout path data"
        return self._choose_reactive_turret_locations_for_path_counts(game_state, path_counts, max_turrets=max_turrets)

    def _choose_best_enemy_scout_spawn(self, game_state, sample_stride=1):
        if self.scout_cost <= 0:
            return None, {}, "scout cost unavailable"

        enemy_mp = float(game_state.get_resource(game_state.MP, player_index=1) or 0.0)
        scout_count = int(enemy_mp // self.scout_cost)
        if scout_count <= 0:
            return None, {}, "enemy cannot afford scouts"

        edge_locations = (
            game_state.game_map.get_edge_locations(game_state.game_map.TOP_LEFT)
            + game_state.game_map.get_edge_locations(game_state.game_map.TOP_RIGHT)
        )
        edge_sets = self._enemy_edge_spawn_sets(game_state)
        predicted_edge = self._predicted_alternating_enemy_edge(game_state)
        if predicted_edge in {"left", "right"}:
            edge_locations = [
                spawn_location
                for spawn_location in edge_locations
                if self._enemy_edge_name(game_state, spawn_location, edge_sets=edge_sets) == predicted_edge
            ]

        best_spawn = None
        best_path_counts = {}
        best_result = None
        best_key = None

        def structure_health_totals(result):
            support_health = 0.0
            total_health = 0.0
            for structure in result.get("structures", []):
                if structure.get("owner") != "p1":
                    continue
                health = float(structure.get("health", 0.0))
                total_health += health
                if structure.get("type") == "support":
                    support_health += health
            return support_health, total_health

        for index, spawn_location in enumerate(edge_locations):
            if int(sample_stride) > 1 and (index % int(sample_stride)) != 0:
                continue
            if game_state.contains_stationary_unit(spawn_location):
                continue
            path = game_state.find_path_to_edge(spawn_location)
            if not path:
                continue
            result = self._simulate(
                game_state,
                enemy_deployments=[
                    {
                        "type": "scout",
                        "x": int(spawn_location[0]),
                        "y": int(spawn_location[1]),
                        "count": int(scout_count),
                    }
                ],
            )
            support_health, total_health = structure_health_totals(result)
            key = (
                float(game_state.my_health) - float(result.get("p1_health", game_state.my_health)),
                -support_health,
                -total_health,
            )
            if best_spawn is None or key > best_key:
                best_spawn = [int(spawn_location[0]), int(spawn_location[1])]
                best_path_counts = self._path_counts_from_path(path, scout_count)
                best_result = result
                best_key = key

        if best_spawn is None:
            return None, {}, "no legal enemy scout simulation spawn"

        summary = (
            f"simulated spawn={best_spawn} scouts={scout_count} "
            f"damage_to_us={best_key[0]:.1f} support_health_left={-best_key[1]:.1f} "
            f"total_structure_health_left={-best_key[2]:.1f}"
        )
        if predicted_edge in {"left", "right"}:
            summary += f" constrained_edge={predicted_edge}"
        if int(sample_stride) > 1:
            summary += f" sample_stride={int(sample_stride)}"
        return best_spawn, best_path_counts, summary

    def _mirror_enemy_spawn(self, game_state, spawn_location):
        return [
            int(game_state.ARENA_SIZE - 1 - int(spawn_location[0])),
            int(game_state.ARENA_SIZE - 1 - int(spawn_location[1])),
        ]

    def _enemy_prediction_key_from_result(self, game_state, result):
        support_health = 0.0
        total_health = 0.0
        for structure in result.get("structures", []):
            if structure.get("owner") != "p1":
                continue
            health = float(structure.get("health", 0.0))
            total_health += health
            if structure.get("type") == "support":
                support_health += health
        return (
            float(game_state.my_health) - float(result.get("p1_health", game_state.my_health)),
            -support_health,
            -total_health,
        )

    def _evaluate_paired_scout_simulations(self, simulation_game_state, deployment_game_state, scout_count):
        simulation_state = self._snapshot_simulation_state(
            simulation_game_state,
            include_predicted_enemy_rebuilds=True,
            include_planned_friendly_structures=False,
        )
        planned_structure_locations = self._planned_structure_locations(deployment_game_state)
        edge_sets = self._our_edge_spawn_sets(deployment_game_state)
        disallowed_spawns = self._disallowed_scout_spawn_locations(deployment_game_state)
        enemy_edge_sets = self._enemy_edge_spawn_sets(simulation_game_state)
        predicted_edge = self._predicted_alternating_enemy_edge(simulation_game_state)
        edge_locations = (
            deployment_game_state.game_map.get_edge_locations(deployment_game_state.game_map.BOTTOM_LEFT)
            + deployment_game_state.game_map.get_edge_locations(deployment_game_state.game_map.BOTTOM_RIGHT)
        )

        enemy_scout_count = 0
        if self.scout_cost > 0:
            enemy_mp = float(simulation_game_state.get_resource(simulation_game_state.MP, player_index=1) or 0.0)
            enemy_scout_count = int(enemy_mp // self.scout_cost)

        candidates = []
        best_enemy_prediction = None

        for spawn in edge_locations:
            if not self._is_allowed_scout_spawn(
                deployment_game_state,
                spawn,
                disallowed_spawns=disallowed_spawns,
            ):
                continue
            if self._spawn_blocked_by_planned_structure(
                deployment_game_state,
                spawn,
                planned_structure_locations,
            ):
                continue
            if not deployment_game_state.can_spawn(self.scout_hand, spawn, 1):
                continue
            if not self._has_reachable_edge_path(deployment_game_state, spawn):
                continue

            enemy_spawn = self._mirror_enemy_spawn(simulation_game_state, spawn)
            enemy_edge = self._enemy_edge_name(
                simulation_game_state,
                enemy_spawn,
                edge_sets=enemy_edge_sets,
            )
            enemy_path_counts = {}
            enemy_deployments = []
            if enemy_scout_count > 0 and not simulation_game_state.contains_stationary_unit(enemy_spawn):
                enemy_path = simulation_game_state.find_path_to_edge(enemy_spawn)
                if enemy_path:
                    enemy_path_counts = self._path_counts_from_path(enemy_path, enemy_scout_count)
                    enemy_deployments = [
                        {
                            "type": "scout",
                            "x": int(enemy_spawn[0]),
                            "y": int(enemy_spawn[1]),
                            "count": int(enemy_scout_count),
                        }
                    ]

            deployments = [
                {
                    "type": "scout",
                    "x": int(spawn[0]),
                    "y": int(spawn[1]),
                    "count": int(scout_count),
                }
            ]
            result = self._simulate_from_snapshot(
                simulation_state,
                our_deployments=deployments,
                enemy_deployments=enemy_deployments,
            )
            score_components = self._score_spawn_components(simulation_state, result)
            score = score_components["score"]
            enemy_key = self._enemy_prediction_key_from_result(simulation_game_state, result)

            debug_write(
                f"t{deployment_game_state.turn_number} paired "
                f"ours=[{int(spawn[0])},{int(spawn[1])}] "
                f"enemy=[{int(enemy_spawn[0])},{int(enemy_spawn[1])}] "
                f"{int(round(score))}"
            )

            candidate = {
                "spawn": spawn,
                "breaches": float(result.get("p1_breaches", 0)),
                "score": score,
                "edge": self._our_edge_name(deployment_game_state, spawn, edge_sets=edge_sets),
                "enemy_spawn": enemy_spawn,
                "enemy_path_counts": enemy_path_counts,
                "enemy_key": enemy_key,
            }
            candidates.append(candidate)

            if (
                enemy_deployments
                and (predicted_edge not in {"left", "right"} or enemy_edge == predicted_edge)
                and (
                best_enemy_prediction is None or enemy_key > best_enemy_prediction["key"]
                )
            ):
                summary = (
                    f"paired simulated spawn={enemy_spawn} scouts={enemy_scout_count} "
                    f"damage_to_us={enemy_key[0]:.1f} "
                    f"support_health_left={-enemy_key[1]:.1f} "
                    f"total_structure_health_left={-enemy_key[2]:.1f}"
                )
                if predicted_edge in {"left", "right"}:
                    summary += f" constrained_edge={predicted_edge}"
                best_enemy_prediction = {
                    "spawn": [int(enemy_spawn[0]), int(enemy_spawn[1])],
                    "path_counts": enemy_path_counts,
                    "summary": summary,
                    "key": enemy_key,
                }

        return candidates, best_enemy_prediction

    def get_my_turn_history(self):
        history = []
        for turn in self._friendly_turn_history:
            spawn_counts = {self.scout_hand: 0, self.emp_hand: 0, self.scrambler_hand: 0}
            breach_counts = {self.scout_hand: 0, self.emp_hand: 0, self.scrambler_hand: 0}
            destroyed_counts = {self.scout_hand: 0, self.emp_hand: 0, self.scrambler_hand: 0}
            destroyed_by_counts = {"defense": 0, "interceptor": 0, "other": 0, "mixed": 0, "unknown": 0}
            spawns = []
            breaches = []
            destroyed = []
            for unit_id in turn["unit_ids"]:
                tracked = self._friendly_units.get(unit_id)
                if tracked is None:
                    continue
                spawn_counts[tracked["unit"]] += 1
                spawn_entry = {
                    "unit": tracked["unit"],
                    "x": tracked["x"],
                    "y": tracked["y"],
                    "id": tracked["id"],
                    "breached": tracked["breached"],
                    "destroyed": tracked["destroyed"],
                    "destroyed_by": tracked["destroyed_by"],
                    "outcome": "breached" if tracked["breached"] else ("destroyed" if tracked["destroyed"] else "alive"),
                }
                if tracked["breach_x"] is not None:
                    spawn_entry["breach_x"] = tracked["breach_x"]
                    spawn_entry["breach_y"] = tracked["breach_y"]
                    breaches.append({"unit": tracked["unit"], "x": tracked["breach_x"], "y": tracked["breach_y"], "id": tracked["id"]})
                    breach_counts[tracked["unit"]] += 1
                if tracked["death_x"] is not None:
                    spawn_entry["death_x"] = tracked["death_x"]
                    spawn_entry["death_y"] = tracked["death_y"]
                    destroyed.append(
                        {
                            "unit": tracked["unit"],
                            "x": tracked["death_x"],
                            "y": tracked["death_y"],
                            "id": tracked["id"],
                            "destroyed_by": tracked["destroyed_by"],
                            "removed": tracked["removed"],
                        }
                    )
                    destroyed_counts[tracked["unit"]] += 1
                    destroyed_by_counts[tracked["destroyed_by"] or "unknown"] += 1
                spawns.append(spawn_entry)
            history.append(
                {
                    "turn": turn["turn"],
                    "spawn_counts": spawn_counts,
                    "spawn_count": len(spawns),
                    "spawns": spawns,
                    "breach_counts": breach_counts,
                    "breach_count": len(breaches),
                    "breaches": breaches,
                    "destroyed_counts": destroyed_counts,
                    "destroyed_count": len(destroyed),
                    "destroyed_by_counts": destroyed_by_counts,
                    "destroyed": destroyed,
                }
            )
        return history

    def get_last_search_summary(self):
        return self.last_search_summary

    def _ensure_engine_available(self):
        if self._engine_cli_path.exists() and os.access(self._engine_cli_path, os.X_OK):
            return
        raise RuntimeError(
            "Planner engine not available. "
            f"Checked {self._engine_cli_path} from base dir {THIS_DIR}"
        )

    def _serialize_structures(self, game_state, include_planned_friendly_structures=True):
        friendly = {}
        enemy = {}
        for location in game_state.game_map:
            x, y = location
            for unit in game_state.game_map[x, y]:
                if not unit.stationary:
                    continue
                unit_index = gamelib.game_state.UNIT_TYPE_TO_INDEX[unit.unit_type]
                payload = {
                    "type": self._unit_index_to_engine[unit_index],
                    "x": x,
                    "y": y,
                    "upgraded": bool(unit.upgraded),
                    "health": float(unit.health),
                }
                if unit.player_index == 0:
                    friendly[(x, y)] = payload
                else:
                    enemy[(x, y)] = payload

        remove_hand = self.config["unitInformation"][6]["shorthand"]
        upgrade_hand = self.config["unitInformation"][7]["shorthand"]
        if not include_planned_friendly_structures:
            for entry in game_state._build_stack:
                if len(entry) < 3:
                    continue
                unit_type, x, y = entry[:3]
                key = (int(x), int(y))
                if unit_type == upgrade_hand:
                    structure = friendly.get(key)
                    if structure is not None:
                        structure["upgraded"] = False
                    continue
                if unit_type == remove_hand:
                    continue
                if unit_type in gamelib.game_state.STRUCTURE_TYPES:
                    friendly.pop(key, None)
            return list(friendly.values()), list(enemy.values())

        for entry in game_state._build_stack:
            if len(entry) < 3:
                continue
            unit_type, x, y = entry[:3]
            key = (int(x), int(y))
            if unit_type == remove_hand:
                friendly.pop(key, None)
                continue
            if unit_type == upgrade_hand:
                structure = friendly.get(key)
                if structure is not None:
                    structure["upgraded"] = True
                continue
            if unit_type not in gamelib.game_state.STRUCTURE_TYPES:
                continue
            if key not in friendly:
                unit_index = gamelib.game_state.UNIT_TYPE_TO_INDEX[unit_type]
                unit_config = self.config["unitInformation"][unit_index]
                health = float(unit_config.get("startHealth", 0.0))
                friendly[key] = {
                    "type": self._unit_index_to_engine[unit_index],
                    "x": key[0],
                    "y": key[1],
                    "upgraded": False,
                    "health": health,
                }
        return list(friendly.values()), list(enemy.values())

    def _predicted_enemy_rebuild_structures(self, game_state):
        previous_turn_number = int(game_state.turn_number) - 1
        if previous_turn_number < 0:
            return []

        rebuilds = []
        for tracked in self._enemy_structures.values():
            if not tracked.get("destroyed"):
                continue
            if int(tracked.get("death_turn", -1)) != previous_turn_number:
                continue
            if tracked.get("removed"):
                continue
            rebuilds.append(
                self._structure_payload_from_config(
                    tracked["unit_index"],
                    tracked["x"],
                    tracked["y"],
                    upgraded=tracked.get("upgraded", False),
                )
            )
        return rebuilds

    def _serialize_structures_for_scout_planning(self, game_state, include_planned_friendly_structures=True):
        friendly_structures, enemy_structures = self._serialize_structures(
            game_state,
            include_planned_friendly_structures=include_planned_friendly_structures,
        )
        enemy_by_location = {
            (int(structure["x"]), int(structure["y"])): dict(structure)
            for structure in enemy_structures
        }

        for structure in self._predicted_enemy_rebuild_structures(game_state):
            location_key = (int(structure["x"]), int(structure["y"]))
            if location_key in enemy_by_location:
                continue
            enemy_by_location[location_key] = structure

        return friendly_structures, list(enemy_by_location.values())

    def _simulate(self, game_state, our_deployments=None, enemy_deployments=None):
        self._ensure_engine_available()
        simulation_state = self._snapshot_simulation_state(game_state)
        payload = {
            "p1_health": simulation_state["p1_health"],
            "p2_health": simulation_state["p2_health"],
            "p1_structures": simulation_state["p1_structures"],
            "p2_structures": simulation_state["p2_structures"],
            "p1_deployments": our_deployments or [],
            "p2_deployments": enemy_deployments or [],
        }
        result = subprocess.run(
            [str(self._engine_cli_path), "--json", "-"],
            cwd=THIS_DIR,
            input=json.dumps(payload),
            check=False,
            capture_output=True,
            text=True,
        )
        if result.returncode != 0:
            message = (result.stderr or result.stdout).strip()
            raise RuntimeError(f"Planner engine failed: {message}")
        return json.loads(result.stdout)

    def _snapshot_simulation_state(
        self,
        game_state,
        include_predicted_enemy_rebuilds=False,
        include_planned_friendly_structures=True,
    ):
        if include_predicted_enemy_rebuilds:
            friendly_structures, enemy_structures = self._serialize_structures_for_scout_planning(
                game_state,
                include_planned_friendly_structures=include_planned_friendly_structures,
            )
        else:
            friendly_structures, enemy_structures = self._serialize_structures(
                game_state,
                include_planned_friendly_structures=include_planned_friendly_structures,
            )
        return {
            "p1_health": float(game_state.my_health),
            "p2_health": float(game_state.enemy_health),
            "p1_structures": friendly_structures,
            "p2_structures": enemy_structures,
        }

    def _planned_structure_locations(self, game_state):
        planned = set()
        remove_hand = self.config["unitInformation"][6]["shorthand"]
        for entry in game_state._build_stack:
            if len(entry) < 3:
                continue
            unit_type, x, y = entry[:3]
            location = (int(x), int(y))
            if unit_type == remove_hand:
                planned.discard(location)
                continue
            if unit_type in gamelib.game_state.STRUCTURE_TYPES:
                planned.add(location)
        return planned

    def _spawn_blocked_by_planned_structure(self, game_state, spawn_location, planned_structure_locations=None):
        if planned_structure_locations is None:
            planned_structure_locations = self._planned_structure_locations(game_state)
        return (int(spawn_location[0]), int(spawn_location[1])) in planned_structure_locations

    def _has_reachable_edge_path(self, game_state, spawn_location):
        target_edge = game_state.get_target_edge(spawn_location)
        target_edge_locations = {
            (int(location[0]), int(location[1]))
            for location in game_state.game_map.get_edge_locations(target_edge)
        }
        path = game_state.find_path_to_edge(spawn_location, target_edge=target_edge)
        if not path:
            return False
        final_location = (int(path[-1][0]), int(path[-1][1]))
        return final_location in target_edge_locations

    def _simulate_from_snapshot(self, simulation_state, our_deployments=None, enemy_deployments=None):
        self._ensure_engine_available()
        payload = {
            "p1_health": simulation_state["p1_health"],
            "p2_health": simulation_state["p2_health"],
            "p1_structures": simulation_state["p1_structures"],
            "p2_structures": simulation_state["p2_structures"],
            "p1_deployments": our_deployments or [],
            "p2_deployments": enemy_deployments or [],
        }
        result = subprocess.run(
            [str(self._engine_cli_path), "--json", "-"],
            cwd=THIS_DIR,
            input=json.dumps(payload),
            check=False,
            capture_output=True,
            text=True,
        )
        if result.returncode != 0:
            message = (result.stderr or result.stdout).strip()
            raise RuntimeError(f"Planner engine failed: {message}")
        return json.loads(result.stdout)

    def plan_turn(self, state):
        game_state = gamelib.GameState(self.config, json.dumps(state))
        game_state.suppress_warnings(True)
        simulation_game_state = gamelib.GameState(self.config, json.dumps(state))
        simulation_game_state.suppress_warnings(True)
        scout_decision_seconds = 0.0
        turret_decision_seconds = 0.0

        if int(game_state.turn_number) >= 1:
            self._enemy_compute_ms_by_turn[int(game_state.turn_number) - 1] = self._enemy_compute_time_ms(game_state)

        if game_state.turn_number == 0:
            support_locations = [[8, 6], [9, 6], [9, 7], [8, 7]]
            turret_locations = [[7, 8], [10, 8]]
            turret_locations = [
                location
                for location in turret_locations
                if not self._should_skip_legacy_mid_turret(game_state, location)
            ]
            scout_location = [11, 2]
            scout_count = min(5, game_state.number_affordable(self.scout_hand))

            game_state.attempt_spawn(self.support_hand, support_locations)
            game_state.attempt_upgrade(support_locations)
            game_state.attempt_spawn(self.turret_hand, turret_locations)
            if scout_count > 0 and game_state.can_spawn(self.scout_hand, scout_location, 1):
                game_state.attempt_spawn(self.scout_hand, scout_location, scout_count)

            self.last_search_summary = (
                "Planner turn 0 opening "
                f"supports={support_locations} turrets={turret_locations} "
                f"scout_spawn={scout_location} scouts={scout_count}"
            )
            self._debug_decision_timing(game_state.turn_number, scout_decision_seconds, turret_decision_seconds)
            return list(game_state._build_stack), list(game_state._deploy_stack)

        if game_state.turn_number == 1:
            priority_dual_turret_response = self._previous_turn_dual_turret_damage_priority(game_state)
            passive_support_result = self._add_passive_turn_supports(game_state)
            desired_supports = [[7, 7]]
            support_locations = []
            upgraded_supports = []
            for location in desired_supports:
                support = self._structure_at(game_state, location, self.support_hand)
                if support is None and game_state.can_spawn(self.support_hand, location):
                    if game_state.attempt_spawn(self.support_hand, location):
                        support_locations.append(list(location))
                    support = self._structure_at(game_state, location, self.support_hand)
                if support is not None and not support.upgraded:
                    if game_state.attempt_upgrade(location):
                        upgraded_supports.append(list(location))

            desired_turrets = [[10, 6]]
            turret_locations = []
            for location in desired_turrets:
                if self._should_skip_legacy_mid_turret(game_state, location):
                    continue
                if game_state.can_spawn(self.turret_hand, location):
                    if game_state.attempt_spawn(self.turret_hand, location):
                        turret_locations.append(list(location))

            scout_count = min(5, game_state.number_affordable(self.scout_hand))
            scout_location = None
            score = None
            if scout_count > 0:
                scout_decision_start = time.perf_counter()
                scout_location, score = self._choose_plan(game_state, scout_count)
                scout_decision_seconds = time.perf_counter() - scout_decision_start
                if scout_location is not None:
                    game_state.attempt_spawn(self.scout_hand, scout_location, scout_count)

            if (support_locations or upgraded_supports or turret_locations) and scout_location is not None and score is not None:
                self.last_search_summary = (
                    f"Planner turn 1 fixed defense supports={support_locations} upgraded_supports={upgraded_supports} "
                    f"priority_dual_turret_response={priority_dual_turret_response} "
                    f"passive_supports_triggered={passive_support_result['triggered']} "
                    f"passive_supports_spawned={passive_support_result['spawned']} "
                    f"passive_supports_upgraded={passive_support_result['upgraded']} "
                    f"turrets={turret_locations} "
                    f"spawn={scout_location} scouts={scout_count} score={score:.1f}"
                )
            elif support_locations or upgraded_supports or turret_locations:
                self.last_search_summary = (
                    f"Planner turn 1 fixed defense supports={support_locations} upgraded_supports={upgraded_supports} "
                    f"priority_dual_turret_response={priority_dual_turret_response} "
                    f"passive_supports_triggered={passive_support_result['triggered']} "
                    f"passive_supports_spawned={passive_support_result['spawned']} "
                    f"passive_supports_upgraded={passive_support_result['upgraded']} "
                    f"turrets={turret_locations}"
                )
            elif scout_location is not None and score is not None:
                self.last_search_summary = (
                    f"Planner turn 1 passive_supports_triggered={passive_support_result['triggered']} "
                    f"priority_dual_turret_response={priority_dual_turret_response} "
                    f"passive_supports_spawned={passive_support_result['spawned']} "
                    f"passive_supports_upgraded={passive_support_result['upgraded']} "
                    f"spawn={scout_location} scouts={scout_count} score={score:.1f}"
                )
            else:
                self.last_search_summary = (
                    "Planner turn 1 no legal turret or scout actions "
                    f"priority_dual_turret_response={priority_dual_turret_response} "
                    f"passive_supports_triggered={passive_support_result['triggered']} "
                    f"passive_supports_spawned={passive_support_result['spawned']} "
                    f"passive_supports_upgraded={passive_support_result['upgraded']}"
                )
            self._debug_decision_timing(game_state.turn_number, scout_decision_seconds, turret_decision_seconds)
            return list(game_state._build_stack), list(game_state._deploy_stack)

        hardcoded_turret_sequence = self._execute_hardcoded_turret_sequence(game_state)
        if hardcoded_turret_sequence["triggered"]:
            scout_count = min(5, game_state.number_affordable(self.scout_hand))
            scout_location = None
            score = None
            if scout_count > 0:
                scout_decision_start = time.perf_counter()
                scout_location, score = self._choose_plan(game_state, scout_count)
                scout_decision_seconds = time.perf_counter() - scout_decision_start
                if scout_location is not None:
                    game_state.attempt_spawn(self.scout_hand, scout_location, scout_count)

            self.last_search_summary = hardcoded_turret_sequence["summary"]
            if scout_location is not None and score is not None:
                self.last_search_summary += (
                    f" spawn={scout_location} scouts={scout_count} score={score:.1f}"
                )
            self._debug_decision_timing(game_state.turn_number, scout_decision_seconds, turret_decision_seconds)
            return list(game_state._build_stack), list(game_state._deploy_stack)

        priority_dual_turret_response = self._previous_turn_dual_turret_damage_priority(game_state)
        passive_support_result = self._add_passive_turn_supports(game_state)
        rebuilt_supports, upgraded_supports, rebuilt_turrets = self._restore_core_defenses(game_state)
        breach_response_turrets = self._previous_turn_edge_breach_turrets(game_state)
        repeated_edge_end_fortification = self._fortify_repeated_enemy_edge_end_turn2(game_state)
        scout_count = min(5, game_state.number_affordable(self.scout_hand))
        paired_spawn_candidates = []
        paired_enemy_prediction = None
        if scout_count > 0:
            paired_spawn_candidates, paired_enemy_prediction = self._evaluate_paired_scout_simulations(
                simulation_game_state,
                game_state,
                scout_count,
            )

        affordable_turrets = self._count_affordable_turrets(game_state)
        last_enemy_turn_number = game_state.turn_number - 1
        enemy_previous_compute_ms = self._enemy_compute_time_ms(game_state)
        predicted_edge = self._predicted_alternating_enemy_edge(game_state)
        strict_low_compute_data = self._all_low_compute_enemy_trajectory_data(
            game_state,
            game_state.turn_number,
            predicted_edge=predicted_edge,
        )
        if strict_low_compute_data is not None:
            strict_low_compute_data["mode"] = "historical"
        elif enemy_previous_compute_ms < self.strict_enemy_compute_ms_threshold:
            strict_low_compute_data = self._previous_low_compute_enemy_trajectory_data(
                game_state,
                game_state.turn_number,
                predicted_edge=predicted_edge,
            )
        use_strict_low_compute_rule = strict_low_compute_data is not None
        use_fast_reactive_rule = (
            not use_strict_low_compute_rule
            and
            game_state.turn_number >= 2
            and enemy_previous_compute_ms < self.fast_enemy_compute_ms_threshold
        )
        ignore_reactive_constraints = False
        actual_last_enemy_path_counts = self._enemy_scout_path_counts(last_enemy_turn_number)
        last_enemy_primary_spawn = self._primary_enemy_scout_spawn(last_enemy_turn_number)
        predicted_last_enemy = self._predicted_enemy_scout_paths.get(last_enemy_turn_number)
        prediction_matched = False
        if predicted_last_enemy is not None:
            prediction_matched = self._path_prediction_matches(
                predicted_last_enemy.get("path_counts", {}),
                actual_last_enemy_path_counts,
            )

        reactive_turrets = []
        reactive_reason = None
        reactive_basis = None
        reactive_path_counts = {}
        reactive_allow_on_path_tiles = set()
        reactive_spawn_locations = set()
        if last_enemy_primary_spawn is not None:
            reactive_spawn_locations.add((int(last_enemy_primary_spawn[0]), int(last_enemy_primary_spawn[1])))
        simulated_enemy_spawn = None
        simulated_enemy_path_counts = {}
        simulated_enemy_prediction_summary = None
        used_fast_observed_path = False
        used_fast_simulated_fallback = False
        turret_decision_start = time.perf_counter()
        if affordable_turrets > 0:
            if use_strict_low_compute_rule:
                if strict_low_compute_data.get("mode") == "previous-turn":
                    reactive_basis = (
                        "strict-low-compute previous observed enemy trajectory "
                        f"turns={strict_low_compute_data['turns']} "
                        f"spawns={sorted(strict_low_compute_data['spawn_locations'])}"
                    )
                else:
                    reactive_basis = (
                        "strict-low-compute recent observed enemy trajectories "
                        f"turns={strict_low_compute_data['turns']} "
                        f"spawns={sorted(strict_low_compute_data['spawn_locations'])}"
                    )
                if predicted_edge in {"left", "right"}:
                    reactive_basis += f" predicted_edge={predicted_edge}"
                reactive_path_counts = strict_low_compute_data["path_counts"]
                reactive_spawn_locations = set(strict_low_compute_data["spawn_locations"])
                reactive_allow_on_path_tiles = set(strict_low_compute_data["allow_on_path_tiles"])
                reactive_turrets, reactive_reason = self._choose_reactive_turret_locations_for_path_counts(
                    game_state,
                    reactive_path_counts,
                    max_turrets=affordable_turrets,
                    allow_on_path_tiles=reactive_allow_on_path_tiles,
                    ignore_reactive_constraints=ignore_reactive_constraints,
                )
            elif use_fast_reactive_rule:
                last_turn_marked_spawn = self._fast_reactive_spawn_marks.get(game_state.turn_number - 1)
                should_use_fast_simulation = (
                    last_enemy_primary_spawn is not None
                    and last_turn_marked_spawn is not None
                    and tuple(last_turn_marked_spawn) == tuple(last_enemy_primary_spawn)
                )

                if not should_use_fast_simulation and actual_last_enemy_path_counts:
                    reactive_basis = (
                        f"fast-mode observed enemy path from turn {last_enemy_turn_number} "
                        f"spawn={last_enemy_primary_spawn}"
                    )
                    reactive_path_counts = actual_last_enemy_path_counts
                    reactive_allow_on_path_tiles = self._reactive_on_path_tiles_for_path_counts(
                        reactive_path_counts
                    )
                    used_fast_observed_path = True
                    reactive_turrets, reactive_reason = self._choose_reactive_turret_locations_for_path_counts(
                        game_state,
                        reactive_path_counts,
                        max_turrets=affordable_turrets,
                        allow_on_path_tiles=reactive_allow_on_path_tiles,
                        ignore_reactive_constraints=ignore_reactive_constraints,
                    )
                else:
                    if paired_enemy_prediction is not None:
                        simulated_enemy_spawn = paired_enemy_prediction["spawn"]
                        simulated_enemy_path_counts = paired_enemy_prediction["path_counts"]
                        simulated_enemy_prediction_summary = paired_enemy_prediction["summary"]
                    else:
                        simulated_enemy_spawn, simulated_enemy_path_counts, simulated_enemy_prediction_summary = self._choose_best_enemy_scout_spawn(
                            simulation_game_state
                        )
                    reactive_reason = simulated_enemy_prediction_summary
                    used_fast_simulated_fallback = True
                    if simulated_enemy_path_counts:
                        reactive_basis = (
                            f"fast-mode simulated fallback due to repeated spawn mark="
                            f"{last_enemy_primary_spawn}"
                        )
                        reactive_path_counts = simulated_enemy_path_counts
                        reactive_allow_on_path_tiles = self._reactive_on_path_tiles_for_path_counts(
                            reactive_path_counts
                        )
                        reactive_turrets, selection_reason = self._choose_reactive_turret_locations_for_path_counts(
                            game_state,
                            simulated_enemy_path_counts,
                            max_turrets=affordable_turrets,
                            allow_on_path_tiles=reactive_allow_on_path_tiles,
                            ignore_reactive_constraints=ignore_reactive_constraints,
                        )
                        if selection_reason:
                            reactive_reason = f"{reactive_reason}; {selection_reason}"
                    else:
                        reactive_reason = reactive_reason or "no simulated enemy scout trajectory available"
            elif game_state.turn_number >= 3 and actual_last_enemy_path_counts and not prediction_matched:
                reactive_basis = (
                    f"observed enemy path from turn {last_enemy_turn_number} after prediction miss"
                )
                reactive_path_counts = actual_last_enemy_path_counts
                reactive_allow_on_path_tiles = self._reactive_on_path_tiles_for_path_counts(
                    reactive_path_counts
                )
                reactive_turrets, reactive_reason = self._choose_reactive_turret_locations_for_path_counts(
                    game_state,
                    actual_last_enemy_path_counts,
                    max_turrets=affordable_turrets,
                    allow_on_path_tiles=reactive_allow_on_path_tiles,
                    ignore_reactive_constraints=ignore_reactive_constraints,
                )
            else:
                if paired_enemy_prediction is not None:
                    simulated_enemy_spawn = paired_enemy_prediction["spawn"]
                    simulated_enemy_path_counts = paired_enemy_prediction["path_counts"]
                    simulated_enemy_prediction_summary = paired_enemy_prediction["summary"]
                else:
                    simulated_enemy_spawn, simulated_enemy_path_counts, simulated_enemy_prediction_summary = self._choose_best_enemy_scout_spawn(
                        simulation_game_state
                    )
                reactive_reason = simulated_enemy_prediction_summary
                if simulated_enemy_path_counts:
                    reactive_basis = f"simulated enemy best-case spawn={simulated_enemy_spawn}"
                    reactive_path_counts = simulated_enemy_path_counts
                    reactive_allow_on_path_tiles = self._reactive_on_path_tiles_for_path_counts(
                        reactive_path_counts
                    )
                    reactive_turrets, selection_reason = self._choose_reactive_turret_locations_for_path_counts(
                        game_state,
                        simulated_enemy_path_counts,
                        max_turrets=affordable_turrets,
                        allow_on_path_tiles=reactive_allow_on_path_tiles,
                        ignore_reactive_constraints=ignore_reactive_constraints,
                    )
                    if selection_reason:
                        reactive_reason = f"{reactive_reason}; {selection_reason}"

        upgraded_reactive_turrets = []
        if affordable_turrets > 0 and reactive_basis is not None:
            concentrated_spawn_pattern, recent_spawn_set = self._enemy_spawn_pattern_is_concentrated(
                game_state.turn_number,
                window_size=4,
            )
            should_prefer_trajectory_upgrades = (
                int(game_state.turn_number) >= 4
                and concentrated_spawn_pattern
                and bool(reactive_path_counts)
                and len(reactive_turrets) < affordable_turrets
            )
            should_upgrade_leftover_budget_on_trajectory = (
                not use_strict_low_compute_rule
                and bool(reactive_path_counts)
                and len(reactive_turrets) < affordable_turrets
            )

            if reactive_turrets:
                placed_count = int(game_state.attempt_spawn(self.turret_hand, reactive_turrets) or 0)
            else:
                placed_count = 0
            remaining_reactive_budget = max(0, int(affordable_turrets) - int(placed_count))

            if used_fast_observed_path and placed_count > 0 and last_enemy_primary_spawn is not None:
                self._fast_reactive_spawn_marks[game_state.turn_number] = [
                    int(last_enemy_primary_spawn[0]),
                    int(last_enemy_primary_spawn[1]),
                ]

            if use_strict_low_compute_rule:
                upgraded_reactive_turrets = self._upgrade_existing_turrets_near_trajectory(
                    game_state,
                    reactive_path_counts,
                    allow_on_path_tiles=reactive_allow_on_path_tiles,
                    prefer_healthiest=True,
                )
                if reactive_reason:
                    reactive_reason = (
                        f"{reactive_reason}; strict_low_compute_upgrades_only_outside_known_trajectories=false"
                    )
            elif should_prefer_trajectory_upgrades:
                upgraded_reactive_turrets = self._upgrade_existing_turrets_near_trajectory(
                    game_state,
                    reactive_path_counts,
                    allow_on_path_tiles=reactive_allow_on_path_tiles,
                    prefer_healthiest=True,
                )
                if upgraded_reactive_turrets and reactive_reason:
                    reactive_reason = (
                        f"{reactive_reason}; stable_last_4_enemy_spawns={sorted(recent_spawn_set)}"
                        "; preferred_upgrades_over_filler_placements=true"
                    )
            elif should_upgrade_leftover_budget_on_trajectory:
                upgraded_reactive_turrets = self._upgrade_existing_turrets_near_trajectory(
                    game_state,
                    reactive_path_counts,
                    allow_on_path_tiles=reactive_allow_on_path_tiles,
                    prefer_healthiest=True,
                    max_upgrades=remaining_reactive_budget,
                )
                if upgraded_reactive_turrets and reactive_reason:
                    reactive_reason = (
                        f"{reactive_reason}; leftover_reactive_budget_redirected_to_trajectory_upgrades={remaining_reactive_budget}"
                    )
            elif (
                used_fast_simulated_fallback
                and reactive_path_counts
                and placed_count < max(1, len(reactive_turrets))
            ):
                upgraded_reactive_turrets = self._upgrade_existing_turrets_near_trajectory(
                    game_state,
                    reactive_path_counts,
                    allow_on_path_tiles=reactive_allow_on_path_tiles,
                    max_upgrades=remaining_reactive_budget,
                )

        if simulated_enemy_path_counts:
            next_enemy_spawn = simulated_enemy_spawn
            next_enemy_path_counts = simulated_enemy_path_counts
            next_enemy_prediction_summary = simulated_enemy_prediction_summary
            if next_enemy_prediction_summary:
                next_enemy_prediction_summary = f"{next_enemy_prediction_summary}; reused_for_next_turn_prediction=true"
        elif paired_enemy_prediction is not None:
            next_enemy_spawn = paired_enemy_prediction["spawn"]
            next_enemy_path_counts = paired_enemy_prediction["path_counts"]
            next_enemy_prediction_summary = paired_enemy_prediction["summary"]
        else:
            next_enemy_spawn, next_enemy_path_counts, next_enemy_prediction_summary = self._choose_best_enemy_scout_spawn(
                simulation_game_state,
            )
        if next_enemy_path_counts:
            self._record_enemy_path_prediction(
                game_state.turn_number,
                next_enemy_spawn,
                next_enemy_path_counts,
                summary=next_enemy_prediction_summary,
            )
        turret_decision_seconds = time.perf_counter() - turret_decision_start

        scout_count = min(5, game_state.number_affordable(self.scout_hand))
        if scout_count <= 0:
            self.last_search_summary = (
                f"Planner turn {game_state.turn_number} "
                f"priority_dual_turret_response={priority_dual_turret_response} "
                f"passive_supports_triggered={passive_support_result['triggered']} "
                f"passive_supports_spawned={passive_support_result['spawned']} "
                f"passive_supports_upgraded={passive_support_result['upgraded']} "
                f"rebuilt_supports={rebuilt_supports} upgraded_supports={upgraded_supports} "
                f"turn2_repeated_edge_end_fortification={repeated_edge_end_fortification} "
                f"rebuilt_turrets={rebuilt_turrets} breach_response_turrets={breach_response_turrets} "
                f"reactive_turrets={reactive_turrets} "
                f"upgraded_reactive_turrets={upgraded_reactive_turrets} "
                f"prediction_matched_last_turn={prediction_matched}"
            )
            if use_fast_reactive_rule:
                self.last_search_summary += (
                    f" enemy_prev_compute_ms={enemy_previous_compute_ms:.2f}"
                    f" known_enemy_spawns={sorted(list(reactive_spawn_locations))}"
                )
            if use_strict_low_compute_rule:
                self.last_search_summary += (
                    f" strict_enemy_compute_ms_threshold={self.strict_enemy_compute_ms_threshold:.2f}"
                    f" known_enemy_spawns={sorted(list(reactive_spawn_locations))}"
                )
            self._debug_decision_timing(game_state.turn_number, scout_decision_seconds, turret_decision_seconds)
            return list(game_state._build_stack), []

        scout_decision_start = time.perf_counter()
        spawn_location, score = self._choose_plan(
            game_state,
            scout_count,
            candidates=paired_spawn_candidates if paired_spawn_candidates else None,
        )
        scout_decision_seconds = time.perf_counter() - scout_decision_start
        if spawn_location is None:
            self.last_search_summary = (
                f"Planner turn {game_state.turn_number} "
                f"priority_dual_turret_response={priority_dual_turret_response} "
                f"passive_supports_triggered={passive_support_result['triggered']} "
                f"passive_supports_spawned={passive_support_result['spawned']} "
                f"passive_supports_upgraded={passive_support_result['upgraded']} "
                f"rebuilt_supports={rebuilt_supports} upgraded_supports={upgraded_supports} "
                f"turn2_repeated_edge_end_fortification={repeated_edge_end_fortification} "
                f"rebuilt_turrets={rebuilt_turrets} breach_response_turrets={breach_response_turrets} "
                f"reactive_turrets={reactive_turrets} "
                f"upgraded_reactive_turrets={upgraded_reactive_turrets} "
                f"prediction_matched_last_turn={prediction_matched}"
            )
            if use_fast_reactive_rule:
                self.last_search_summary += (
                    f" enemy_prev_compute_ms={enemy_previous_compute_ms:.2f}"
                    f" known_enemy_spawns={sorted(list(reactive_spawn_locations))}"
                )
            if use_strict_low_compute_rule:
                self.last_search_summary += (
                    f" strict_enemy_compute_ms_threshold={self.strict_enemy_compute_ms_threshold:.2f}"
                    f" known_enemy_spawns={sorted(list(reactive_spawn_locations))}"
                )
            if reactive_basis:
                self.last_search_summary += f" basis={reactive_basis}"
            if reactive_reason:
                self.last_search_summary += f" reason={reactive_reason}"
            self._debug_decision_timing(game_state.turn_number, scout_decision_seconds, turret_decision_seconds)
            return list(game_state._build_stack), list(game_state._deploy_stack)

        game_state.attempt_spawn(self.scout_hand, spawn_location, scout_count)

        self.last_search_summary = (
            f"Planner turn {game_state.turn_number} "
            f"priority_dual_turret_response={priority_dual_turret_response} "
            f"passive_supports_triggered={passive_support_result['triggered']} "
            f"passive_supports_spawned={passive_support_result['spawned']} "
            f"passive_supports_upgraded={passive_support_result['upgraded']} "
            f"rebuilt_supports={rebuilt_supports} upgraded_supports={upgraded_supports} "
            f"turn2_repeated_edge_end_fortification={repeated_edge_end_fortification} "
            f"rebuilt_turrets={rebuilt_turrets} breach_response_turrets={breach_response_turrets} "
            f"reactive_turrets={reactive_turrets} "
            f"upgraded_reactive_turrets={upgraded_reactive_turrets} "
            f"prediction_matched_last_turn={prediction_matched} spawn={spawn_location} scouts={scout_count} score={score:.1f}"
        )
        if use_fast_reactive_rule:
            self.last_search_summary += (
                f" enemy_prev_compute_ms={enemy_previous_compute_ms:.2f}"
                f" known_enemy_spawns={sorted(list(reactive_spawn_locations))}"
            )
        if use_strict_low_compute_rule:
            self.last_search_summary += (
                f" strict_enemy_compute_ms_threshold={self.strict_enemy_compute_ms_threshold:.2f}"
                f" known_enemy_spawns={sorted(list(reactive_spawn_locations))}"
            )
        if reactive_basis:
            self.last_search_summary += f" basis={reactive_basis}"
        if reactive_reason:
            self.last_search_summary += f" reason={reactive_reason}"
        self._debug_decision_timing(game_state.turn_number, scout_decision_seconds, turret_decision_seconds)
        return list(game_state._build_stack), list(game_state._deploy_stack)

    def _choose_plan(self, game_state, scout_count, candidates=None):
        edge_sets = self._our_edge_spawn_sets(game_state)
        disallowed_spawns = self._disallowed_scout_spawn_locations(game_state)
        if candidates is None:
            simulation_state = self._snapshot_simulation_state(
                game_state,
                include_predicted_enemy_rebuilds=True,
            )
            planned_structure_locations = self._planned_structure_locations(game_state)
            edge_locations = (
                game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)
                + game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)
            )

            candidates = []

            for spawn in edge_locations:
                if not self._is_allowed_scout_spawn(
                    game_state,
                    spawn,
                    disallowed_spawns=disallowed_spawns,
                ):
                    continue
                if self._spawn_blocked_by_planned_structure(game_state, spawn, planned_structure_locations):
                    continue
                if not game_state.can_spawn(self.scout_hand, spawn, 1):
                    continue
                if not self._has_reachable_edge_path(game_state, spawn):
                    continue

                deployments = [
                    {"type": "scout", "x": int(spawn[0]), "y": int(spawn[1]), "count": int(scout_count)}
                ]
                result = self._simulate_from_snapshot(simulation_state, our_deployments=deployments)
                breaches = float(result.get("p1_breaches", 0))
                score_components = self._score_spawn_components(
                    simulation_state,
                    result,
                )
                score = score_components["score"]
                debug_write(
                    f"t{game_state.turn_number} [{int(spawn[0])},{int(spawn[1])}] {int(round(score_components['score']))}"
                )
                candidates.append(
                    {
                        "spawn": spawn,
                        "breaches": breaches,
                        "score": score,
                        "edge": self._our_edge_name(game_state, spawn, edge_sets=edge_sets),
                    }
                )
        else:
            planned_structure_locations = self._planned_structure_locations(game_state)
            candidates = [
                candidate
                for candidate in candidates
                if self._is_allowed_scout_spawn(
                    game_state,
                    candidate["spawn"],
                    disallowed_spawns=disallowed_spawns,
                )
                and not self._spawn_blocked_by_planned_structure(
                    game_state,
                    candidate["spawn"],
                    planned_structure_locations,
                )
                and game_state.can_spawn(self.scout_hand, candidate["spawn"], 1)
                and self._has_reachable_edge_path(game_state, candidate["spawn"])
            ]

        if not candidates:
            return None, float("-inf")

        if int(game_state.turn_number) >= 1:
            last_friendly_spawn = self._primary_friendly_scout_spawn(int(game_state.turn_number) - 1)
            last_edge = self._our_edge_name(game_state, last_friendly_spawn, edge_sets=edge_sets)
            if last_edge in {"left", "right"}:
                opposite_edge = "right" if last_edge == "left" else "left"
                previous_edge_candidates = [candidate for candidate in candidates if candidate["edge"] == last_edge]
                opposite_edge_candidates = [candidate for candidate in candidates if candidate["edge"] == opposite_edge]
                if previous_edge_candidates and opposite_edge_candidates:
                    best_previous_edge_breaches = max(
                        float(candidate["breaches"]) for candidate in previous_edge_candidates
                    )
                    if any(
                        float(candidate["breaches"]) >= best_previous_edge_breaches
                        for candidate in opposite_edge_candidates
                    ):
                        candidates = opposite_edge_candidates
                        debug_write(
                            f"t{game_state.turn_number} preferring {opposite_edge} edge: "
                            f"opposite edge can match/exceed {best_previous_edge_breaches:.0f} breaches "
                            f"from previous deployed {last_edge} edge"
                        )

        best_spawn = None
        best_score = float("-inf")
        best_key = None
        for candidate in candidates:
            spawn = candidate["spawn"]
            score = candidate["score"]
            key = self._candidate_selection_key(candidate)

            if best_spawn is None or key > best_key:
                best_spawn = spawn
                best_score = score
                best_key = key

        return best_spawn, best_score

    def _score_spawn_components(self, simulation_state, result):
        breaches = float(result.get("p1_breaches", 0))
        remaining = float(result.get("p1_remaining_mobiles", 0))

        initial_support_health = 0.0
        final_support_health = 0.0
        for structure in simulation_state.get("p2_structures", []):
            if structure.get("type") == "support":
                initial_support_health += float(structure.get("health", 0.0))
        for structure in result.get("structures", []):
            if structure.get("owner") == "p2" and structure.get("type") == "support":
                final_support_health += float(structure.get("health", 0.0))
        support_damage = initial_support_health - final_support_health

        initial_total_health = sum(float(s.get("health", 0.0)) for s in simulation_state.get("p2_structures", []))
        final_total_health = sum(float(s.get("health", 0.0)) for s in result.get("structures", []) if s.get("owner") == "p2")
        total_damage = initial_total_health - final_total_health

        score = (breaches * 1000000.0) + (support_damage * 100.00) + (total_damage * 1.0) + remaining
        return {
            "breaches": breaches,
            "support_damage": support_damage,
            "total_damage": total_damage,
            "remaining": remaining,
            "score": score,
        }

    def _score_spawn(self, game_state, simulation_state, spawn_location, scout_count, result=None):
        if result is None:
            deployments = [
                {
                    "type": "scout",
                    "x": int(spawn_location[0]),
                    "y": int(spawn_location[1]),
                    "count": int(scout_count),
                }
            ]
            result = self._simulate_from_snapshot(simulation_state, our_deployments=deployments)
        return self._score_spawn_components(simulation_state, result)["score"]


class AlgoStrategy:
    def __init__(self):
        self.planner = Java2CppPlanner()
        self.opening_book = self._load_opening_book()

    def _load_opening_book(self):
        book_path = THIS_DIR / "opening_book.json"
        if not book_path.exists():
            return {}
        try:
            return json.loads(book_path.read_text())
        except Exception as exc:
            debug_write(f"Failed to load opening book at {book_path}: {exc}")
            return {}

    def on_game_start(self, config):
        self.planner.on_game_start(config)
        layouts = self.opening_book.get("layouts", [])
        if layouts:
            self.planner.load_opening_book(layouts)

    def on_turn(self, state):
        self.planner.set_turn_deadline(TURN_TIME_BUDGET_SECONDS)
        build, deploy = self.planner.plan_turn(state)
        summary = self.planner.get_last_search_summary()
        if summary:
            debug_write(summary)
        send_command(json.dumps(build))
        send_command(json.dumps(deploy))

    def on_action_frame(self, state):
        self.planner.on_action_frame(state)

    def start(self):
        debug_write(BANNER_TEXT)
        while True:
            message = get_command()
            parsed = json.loads(message)
            if "unitInformation" in parsed and "turnInfo" not in parsed:
                self.on_game_start(parsed)
                continue

            if "turnInfo" not in parsed:
                debug_write(f"Got unexpected string : {message}")
                continue

            state_type = int(parsed["turnInfo"][0])
            if state_type == 0:
                self.on_turn(parsed)
            elif state_type == 1:
                self.on_action_frame(parsed)
            elif state_type == 2:
                debug_write("Got end state, game over. Stopping algo.")
                break
            else:
                debug_write(f"Got unexpected string with turnInfo: {message}")


if __name__ == "__main__":
    AlgoStrategy().start()
