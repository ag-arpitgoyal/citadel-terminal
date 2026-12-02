import gamelib
import random
import math
import warnings
from sys import maxsize
import json


"""
Most of the algo code you write will be in this file unless you create new
modules yourself. Start by modifying the 'on_turn' function.

Advanced strategy tips: 

  - You can analyze action frames by modifying on_action_frame function

  - The GameState.map object can be manually manipulated to create hypothetical 
  board states. Though, we recommended making a copy of the map to preserve 
  the actual current map state.
"""

class AlgoStrategy(gamelib.AlgoCore):
    def __init__(self):
        super().__init__()
        seed = random.randrange(maxsize)
        random.seed(seed)
        gamelib.debug_write('Random seed: {}'.format(seed))

    def on_game_start(self, config):
        """ 
        Read in config and perform any initial setup here 
        """
        gamelib.debug_write('Configuring your custom algo strategy...')
        self.config = config
        global WALL, SUPPORT, TURRET, SCOUT, DEMOLISHER, INTERCEPTOR, MP, SP
        WALL = config["unitInformation"][0]["shorthand"]
        SUPPORT = config["unitInformation"][1]["shorthand"]
        TURRET = config["unitInformation"][2]["shorthand"]
        SCOUT = config["unitInformation"][3]["shorthand"]
        DEMOLISHER = config["unitInformation"][4]["shorthand"]
        INTERCEPTOR = config["unitInformation"][5]["shorthand"]
        MP = 1
        SP = 0
        # This is a good place to do initial setup
        self.scored_on_locations = []
        self.latest_enemy_path_tiles = []
        self.latest_enemy_breach_locations = []
        self.enemy_path_history_tiles = []
        self.enemy_breach_history_locations = []
        self.current_action_turn = -1
        self.current_turn_enemy_path_tiles = []
        self.current_turn_enemy_path_tile_set = set()
        self.latest_tracked_turn = -1
        self.last_scout_spawn_turn = -10
        self.last_scout_spawn_x = None

        self.support_locations = [[9, 7], [8, 7], [9, 6], [8, 6]]
        self.turret_locations = [
            [4, 11], [23, 11],
            [0, 13], [27, 13],
            [12, 11], [15, 11],
            [6, 10], [21, 10],
            [8, 11], [19, 11],
        ]
        self.wall_locations = [
            [0, 12], [27, 12],
            [2, 13], [25, 13],
            [4, 12], [23, 12],
            [6, 11], [21, 11],
            [8, 12], [19, 12],
            [10, 13], [17, 13],
            [12, 12], [15, 12],
            [13, 11], [14, 11]
        ]
        # Scout spawn options are chosen dynamically each turn.

    def on_turn(self, turn_state):
        """
        This function is called every turn with the game state wrapper as
        an argument. The wrapper stores the state of the arena and has methods
        for querying its state, allocating your current resources as planned
        unit deployments, and transmitting your intended deployments to the
        game engine.
        """
        game_state = gamelib.GameState(self.config, turn_state)
        gamelib.debug_write('Performing turn {} of your custom algo strategy'.format(game_state.turn_number))
        game_state.suppress_warnings(True)  #Comment or remove this line to enable warnings.

        turn_context = self.build_turn_context(game_state)
        self.starter_strategy(game_state, turn_context)

        game_state.submit_turn()


    """
    NOTE: All the methods after this point are part of the sample starter-algo
    strategy and can safely be replaced for your custom algo.
    """

    def starter_strategy(self, game_state, turn_context=None):
        self.maintain_bottom_supports(game_state)
        self.build_support_guard_turrets(game_state)
        self.build_reactive_defense(game_state, turn_context)
        self.add_extra_support_and_upgrade(game_state)
        self.build_structured_frontline_turrets(game_state)
        self.launch_five_scouts(game_state, turn_context)

    def build_turn_context(self, game_state):
        bottom_left_edges = game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)
        bottom_right_edges = game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)
        enemy_turrets_custom = []
        for location in game_state.game_map:
            if not game_state.contains_stationary_unit(location):
                continue
            for unit in game_state.game_map[location]:
                if unit.player_index == 1 and unit.unit_type == TURRET:
                    enemy_turrets_custom.append((
                        location[0],
                        location[1],
                        unit.damage_i,
                        36 if unit.upgraded else 16,
                    ))

        return {
            "bottom_left_edges": bottom_left_edges,
            "bottom_right_edges": bottom_right_edges,
            "bottom_left_edge_set": {tuple(location) for location in bottom_left_edges},
            "bottom_right_edge_set": {tuple(location) for location in bottom_right_edges},
            "friendly_edges": bottom_left_edges + bottom_right_edges,
            "enemy_turrets_custom": enemy_turrets_custom,
        }

    def maintain_bottom_supports(self, game_state):
        self.attempt_spawn_as_much_as_possible(game_state, SUPPORT, self.support_locations)
        if game_state.turn_number == 0:
            self.attempt_upgrade_until_support_count(game_state, self.support_locations, 3)
            return
        self.attempt_upgrade_as_much_as_possible(game_state, self.support_locations)

    def attempt_upgrade_until_support_count(self, game_state, locations, required_count):
        upgraded_supports = self.count_upgraded_supports(game_state)
        if upgraded_supports >= required_count:
            return 0

        upgraded = 0
        for location in locations:
            if upgraded_supports >= required_count:
                break

            upgraded_here = game_state.attempt_upgrade(location)
            if upgraded_here:
                upgraded += upgraded_here
                upgraded_supports += upgraded_here

        return upgraded

    def build_support_guard_turrets(self, game_state):
        self.attempt_spawn_as_much_as_possible(game_state, TURRET, [[7, 8], [10, 8], [10, 5]])

    def add_extra_support_and_upgrade(self, game_state):
        self.attempt_spawn_as_much_as_possible(game_state, SUPPORT, [[7, 6]])
        self.attempt_upgrade_as_much_as_possible(game_state, [[7, 6]])

    def build_structured_frontline_turrets(self, game_state):
        self.attempt_spawn_as_much_as_possible(game_state, TURRET, self.turret_locations)

    def attempt_spawn_as_much_as_possible(self, game_state, unit_type, locations, max_units=None):
        placed = 0
        for location in locations:
            if max_units is not None and placed >= max_units:
                break
            if not game_state.can_spawn(unit_type, location):
                continue
            spawned = game_state.attempt_spawn(unit_type, location, 1)
            if spawned:
                placed += spawned
        return placed

    def attempt_upgrade_as_much_as_possible(self, game_state, locations):
        upgraded = 0
        for location in locations:
            upgraded += game_state.attempt_upgrade(location)
        return upgraded

    def append_history_location(self, history_list, location, max_size=120):
        if not history_list or history_list[-1] != location:
            history_list.append(list(location))
        if len(history_list) > max_size:
            del history_list[:-max_size]

    def launch_five_scouts(self, game_state, turn_context=None):
        candidate_spawns = self.get_scout_spawn_candidates(game_state)
        valid_spawns = [location for location in candidate_spawns if game_state.can_spawn(SCOUT, location)]
        if not valid_spawns:
            return

        reachable_spawns, paths_by_spawn = self.filter_spawns_with_enemy_edge_path(game_state, valid_spawns)
        if not reachable_spawns:
            return

        best_location = self.least_damage_spawn_location(game_state, reachable_spawns, paths_by_spawn, turn_context)
        scout_cost = game_state.type_cost(SCOUT)[MP]
        max_scouts = int(game_state.get_resource(MP) // scout_cost) if scout_cost else 0
        spawned = game_state.attempt_spawn(SCOUT, best_location, max_scouts)
        if spawned:
            self.last_scout_spawn_turn = game_state.turn_number
            self.last_scout_spawn_x = best_location[0]

    def filter_spawns_with_enemy_edge_path(self, game_state, location_options):
        edge_locations_by_target = {}
        reachable = []
        paths_by_spawn = {}
        for location in location_options:
            path = game_state.find_path_to_edge(location)
            if not path:
                continue

            target_edge = game_state.get_target_edge(location)
            if target_edge not in edge_locations_by_target:
                edge_locations_by_target[target_edge] = {
                    tuple(edge_location) for edge_location in game_state.game_map.get_edge_locations(target_edge)
                }
            target_edge_locations = edge_locations_by_target[target_edge]
            if tuple(path[-1]) in target_edge_locations:
                reachable.append(location)
                paths_by_spawn[tuple(location)] = path

        return reachable, paths_by_spawn

    def get_scout_spawn_candidates(self, game_state):
        friendly_edges = game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)
        friendly_edges += game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)

        if not self.has_upgraded_supports_at_least(game_state, 3):
            candidates = [location for location in friendly_edges if 4 <= location[0] <= 11]
        else:
            candidates = [location for location in friendly_edges if location[0] <= 20]

        return self.apply_recent_scout_spawn_spacing(candidates, game_state.turn_number)

    def apply_recent_scout_spawn_spacing(self, candidates, current_turn):
        if self.last_scout_spawn_x is None:
            return candidates
        if current_turn != self.last_scout_spawn_turn + 1:
            return candidates

        return [location for location in candidates if abs(location[0] - self.last_scout_spawn_x) >= 2]

    def count_upgraded_supports(self, game_state):
        upgraded = 0
        for location in game_state.game_map:
            if not game_state.contains_stationary_unit(location):
                continue

            for unit in game_state.game_map[location]:
                if unit.player_index == 0 and unit.unit_type == SUPPORT and unit.upgraded:
                    upgraded += 1
                    break

        return upgraded

    def has_upgraded_supports_at_least(self, game_state, required_count):
        upgraded = 0
        for location in game_state.game_map:
            if not game_state.contains_stationary_unit(location):
                continue

            for unit in game_state.game_map[location]:
                if unit.player_index == 0 and unit.unit_type == SUPPORT and unit.upgraded:
                    upgraded += 1
                    if upgraded >= required_count:
                        return True
                    break

        return False

    def build_reactive_defense(self, game_state, turn_context=None):
        """
        This function builds reactive defenses based on where the enemy scored on us from.
        We can track where the opponent scored by looking at events in action frames 
        as shown in the on_action_frame function
        """
        reactive_path = self.construct_reactive_enemy_path()
        path_set = {tuple(location) for location in reactive_path}
        candidate_locations = []
        removal_locations = []
        seen_candidates = set()
        seen_removals = set()
        if turn_context:
            bottom_left_edges = turn_context["bottom_left_edge_set"]
            bottom_right_edges = turn_context["bottom_right_edge_set"]
        else:
            bottom_left_edges = {tuple(location) for location in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)}
            bottom_right_edges = {tuple(location) for location in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)}
        turret_cost = game_state.type_cost(TURRET)[SP]
        affordable_turrets = int(game_state.get_resource(SP) // turret_cost) if turret_cost else 0
        reactive_turret_limit = 5
        if self.latest_enemy_breach_locations:
            latest_breach = self.latest_enemy_breach_locations[-1]
            if latest_breach[1] >= 11:
                reactive_turret_limit = 3
        max_reactive_turrets = max(0, min(reactive_turret_limit, affordable_turrets))

        # Corner breach override: if enemy breached at these corners, prioritize
        # immediate turret placement there even if they are on tracked path tiles.
        for corner in ([0, 13], [27, 13]):
            corner_key = (corner[0], corner[1])
            if corner in self.latest_enemy_breach_locations and game_state.can_spawn(TURRET, corner):
                seen_candidates.add(corner_key)
                candidate_locations.append(corner)
                if len(candidate_locations) >= max_reactive_turrets:
                    break

        # Use middle-to-start path segment so we defend earlier approach tiles first.
        if reactive_path:
            mid_index = len(reactive_path) // 2
            target_tiles = list(reversed(reactive_path[:mid_index + 1]))
        else:
            # Fallback to most recent breaches if path is unavailable.
            target_tiles = list(reversed(self.latest_enemy_breach_locations))

        if max_reactive_turrets == 0 or not target_tiles:
            return

        for tile in target_tiles:
            x, y = tile

            if y > 9:
                # Aggressive mode near our upper half: try both +-1 and +-2 on x and y.
                # Edge placement is allowed here, but path tiles are still blocked.
                adjacent_options = [
                    [x - 1, y], [x + 1, y],
                    [x, y - 1], [x, y + 1],
                    [x - 2, y], [x + 2, y],
                    [x, y - 2], [x, y + 2],
                ]
                allow_edges = True
            else:
                # Existing behavior for lower half: prefer +-2, fallback +-1 on x and y.
                adjacent_options = []
                left_two = [x - 2, y]
                if game_state.game_map.in_arena_bounds(left_two):
                    adjacent_options.append(left_two)
                else:
                    adjacent_options.append([x - 1, y])

                right_two = [x + 2, y]
                if game_state.game_map.in_arena_bounds(right_two):
                    adjacent_options.append(right_two)
                else:
                    adjacent_options.append([x + 1, y])

                down_two = [x, y - 2]
                if game_state.game_map.in_arena_bounds(down_two):
                    adjacent_options.append(down_two)
                else:
                    adjacent_options.append([x, y - 1])

                up_two = [x, y + 2]
                if game_state.game_map.in_arena_bounds(up_two):
                    adjacent_options.append(up_two)
                else:
                    adjacent_options.append([x, y + 1])
                allow_edges = False

            for candidate in adjacent_options:
                cx, cy = candidate
                candidate_key = (cx, cy)
                if candidate_key in seen_candidates:
                    continue

                if self.is_valid_reactive_turret_location(
                    game_state,
                    candidate,
                    path_set,
                    allow_edges=allow_edges,
                    allow_on_path=False,
                    bottom_left_edges=bottom_left_edges,
                    bottom_right_edges=bottom_right_edges,
                ):
                    seen_candidates.add(candidate_key)
                    candidate_locations.append(candidate)
                    if len(candidate_locations) >= max_reactive_turrets:
                        break
                elif self.is_valid_wall_replacement_location(
                    game_state,
                    candidate,
                    path_set,
                    bottom_left_edges=bottom_left_edges,
                    bottom_right_edges=bottom_right_edges,
                ):
                    if candidate_key not in seen_removals:
                        seen_removals.add(candidate_key)
                        removal_locations.append(candidate)

            if len(candidate_locations) >= max_reactive_turrets:
                break

        # In any case, if we found fewer than 3 placements, expand to +-3
        # on x and y, allow edge placements, and keep path tiles blocked.
        minimum_target = min(3, max_reactive_turrets)
        if len(candidate_locations) < minimum_target:
            for tile in target_tiles:
                x, y = tile
                fallback_options = [
                    [x - 3, y], [x + 3, y],
                    [x, y - 3], [x, y + 3],
                    [x, y],
                ]

                for candidate in fallback_options:
                    cx, cy = candidate
                    candidate_key = (cx, cy)
                    if candidate_key in seen_candidates:
                        continue

                    if self.is_valid_reactive_turret_location(
                        game_state,
                        candidate,
                        path_set,
                        allow_edges=True,
                        allow_on_path=False,
                        bottom_left_edges=bottom_left_edges,
                        bottom_right_edges=bottom_right_edges,
                    ):
                        seen_candidates.add(candidate_key)
                        candidate_locations.append(candidate)
                        if len(candidate_locations) >= minimum_target:
                            break

                if len(candidate_locations) >= minimum_target:
                    break
                if len(candidate_locations) >= max_reactive_turrets:
                    break

        # If +-3 still leaves us below target, try +-4 on x and y.
        if len(candidate_locations) < minimum_target:
            for tile in target_tiles:
                x, y = tile
                fallback_options = [
                    [x - 4, y], [x + 4, y],
                    [x, y - 4], [x, y + 4],
                ]

                for candidate in fallback_options:
                    cx, cy = candidate
                    candidate_key = (cx, cy)
                    if candidate_key in seen_candidates:
                        continue

                    if self.is_valid_reactive_turret_location(
                        game_state,
                        candidate,
                        path_set,
                        allow_edges=True,
                        allow_on_path=False,
                        bottom_left_edges=bottom_left_edges,
                        bottom_right_edges=bottom_right_edges,
                    ):
                        seen_candidates.add(candidate_key)
                        candidate_locations.append(candidate)
                        if len(candidate_locations) >= minimum_target:
                            break

                if len(candidate_locations) >= minimum_target:
                    break
                if len(candidate_locations) >= max_reactive_turrets:
                    break

        if candidate_locations:
            self.attempt_spawn_as_much_as_possible(game_state, TURRET, candidate_locations, max_reactive_turrets)
        if removal_locations:
            game_state.attempt_remove(removal_locations)

    def construct_reactive_enemy_path(self):
        if self.latest_enemy_path_tiles:
            path = list(self.latest_enemy_path_tiles)
        elif self.enemy_path_history_tiles:
            path = list(self.enemy_path_history_tiles[-28:])
        else:
            return []

        # Bias toward the lane that led to the most recent breach.
        if self.latest_enemy_breach_locations:
            breach_x = self.latest_enemy_breach_locations[-1][0]
            lane_path = [tile for tile in path if abs(tile[0] - breach_x) <= 3]
            if len(lane_path) >= 4:
                path = lane_path
        elif self.enemy_breach_history_locations:
            breach_x = self.enemy_breach_history_locations[-1][0]
            lane_path = [tile for tile in path if abs(tile[0] - breach_x) <= 3]
            if len(lane_path) >= 4:
                path = lane_path

        return path

    def is_valid_reactive_turret_location(self, game_state, location, enemy_path_tiles, allow_edges=False, allow_on_path=False, bottom_left_edges=None, bottom_right_edges=None):
        x, y = location

        # Stay on our side only.
        if not game_state.game_map.in_arena_bounds(location):
            return False
        if y > 13:
            return False

        # Usually avoid blocking route tiles unless explicitly allowed.
        if not allow_on_path and (x, y) in enemy_path_tiles:
            return False

        # By default avoid edge tiles; enable for specific reactive modes.
        if not allow_edges:
            location_key = (x, y)
            if bottom_left_edges is None:
                bottom_left_edges = {tuple(edge) for edge in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)}
            if location_key in bottom_left_edges:
                return False
            if bottom_right_edges is None:
                bottom_right_edges = {tuple(edge) for edge in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)}
            if location_key in bottom_right_edges:
                return False

        return game_state.can_spawn(TURRET, location)

    def is_valid_wall_replacement_location(self, game_state, location, enemy_path_tiles, bottom_left_edges=None, bottom_right_edges=None):
        x, y = location
        location_key = (x, y)
        if not game_state.game_map.in_arena_bounds(location):
            return False
        if y > 13:
            return False
        if (x, y) in enemy_path_tiles:
            return False
        if bottom_left_edges is None:
            bottom_left_edges = {tuple(edge) for edge in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT)}
        if location_key in bottom_left_edges:
            return False
        if bottom_right_edges is None:
            bottom_right_edges = {tuple(edge) for edge in game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)}
        if location_key in bottom_right_edges:
            return False
        if location not in self.wall_locations:
            return False
        if not game_state.contains_stationary_unit(location):
            return False

        for unit in game_state.game_map[location]:
            if unit.player_index == 0 and unit.unit_type == WALL:
                return True
        return False

    def least_damage_spawn_location(self, game_state, location_options, paths_by_spawn=None, turn_context=None):
        """
        This function will help us guess which location is the safest to spawn moving units from.
        It gets the path the unit will take then checks locations on that path to 
        estimate the path's damage risk.
        """
        get_attackers = game_state.get_attackers
        if paths_by_spawn is None:
            paths_by_spawn = {}

        min_damage = None
        safest_location = location_options[0]
        tile_damage_cache = {}
        enemy_turrets = turn_context["enemy_turrets_custom"] if turn_context else None

        # Get the damage estimate each path will take
        for location in location_options:
            location_key = tuple(location)
            path = paths_by_spawn.get(location_key)
            if path is None:
                path = game_state.find_path_to_edge(location) or []
            damage = 0
            for path_location in path:
                # Sum real incoming walker damage at each tile (captures turret upgrades).
                tile_key = tuple(path_location)
                cached_damage = tile_damage_cache.get(tile_key)
                if cached_damage is None:
                    if path_location[1] > 13:
                        if enemy_turrets is None:
                            enemy_turrets = []
                            for turret_location in game_state.game_map:
                                if not game_state.contains_stationary_unit(turret_location):
                                    continue
                                for unit in game_state.game_map[turret_location]:
                                    if unit.player_index == 1 and unit.unit_type == TURRET:
                                        enemy_turrets.append((
                                            turret_location[0],
                                            turret_location[1],
                                            unit.damage_i,
                                            36 if unit.upgraded else 16,
                                        ))
                        cached_damage = self.estimate_enemy_turret_damage_with_custom_ranges(
                            path_location,
                            enemy_turrets,
                        )
                    else:
                        cached_damage = sum(attacker.damage_i for attacker in get_attackers(path_location, 0))
                    tile_damage_cache[tile_key] = cached_damage
                damage += cached_damage

            if min_damage is None or damage < min_damage:
                min_damage = damage
                safest_location = location

        # Now just return the location that takes the least damage
        return safest_location

    def estimate_enemy_turret_damage_with_custom_ranges(self, tile, enemy_turrets):
        tile_x, tile_y = tile
        total_damage = 0
        for turret_x, turret_y, turret_damage, attack_range_squared in enemy_turrets:
            dx = tile_x - turret_x
            dy = tile_y - turret_y
            if dx * dx + dy * dy <= attack_range_squared:
                total_damage += turret_damage
        return total_damage

    def on_action_frame(self, turn_string):
        """
        This is the action frame of the game. This function could be called 
        hundreds of times per turn and could slow the algo down so avoid putting slow code here.
        Processing the action frames is complicated so we only suggest it if you have time and experience.
        Full doc on format of a game frame at in json-docs.html in the root of the Starterkit.
        """
        state = json.loads(turn_string)
        events = state["events"]
        turn_info = state.get("turnInfo", [0, 0, 0, 0])
        action_turn = int(turn_info[1])

        if action_turn != self.current_action_turn:
            self.current_action_turn = action_turn
            self.current_turn_enemy_path_tiles = []
            self.current_turn_enemy_path_tile_set = set()

        breaches = events["breach"]
        moves = events.get("move", [])

        # Let's record at what position we get scored on
        append_scored = self.scored_on_locations.append
        recent_enemy_breaches = []
        for breach in breaches:
            location = breach[0]
            unit_owner_self = True if breach[4] == 1 else False
            # When parsing the frame data directly, 
            # 1 is integer for yourself, 2 is opponent (StarterKit code uses 0, 1 as player_index instead)
            if not unit_owner_self:
                append_scored(location)
                recent_enemy_breaches.append(location)
                self.append_history_location(self.enemy_breach_history_locations, location)

        for move in moves:
            if len(move) < 6:
                continue
            end_location = move[1]
            unit_owner = move[5]

            # 1 is self, 2 is opponent in action frame event format.
            if unit_owner != 2:
                continue

            x, y = int(end_location[0]), int(end_location[1])
            if y > 13:
                continue

            tile = (x, y)
            if tile not in self.current_turn_enemy_path_tile_set:
                self.current_turn_enemy_path_tile_set.add(tile)
                self.current_turn_enemy_path_tiles.append([x, y])
                self.append_history_location(self.enemy_path_history_tiles, [x, y])

        if self.current_turn_enemy_path_tiles:
            self.latest_enemy_path_tiles = list(self.current_turn_enemy_path_tiles)
            self.latest_tracked_turn = action_turn
        if recent_enemy_breaches:
            self.latest_enemy_breach_locations = recent_enemy_breaches


if __name__ == "__main__":
    algo = AlgoStrategy()
    algo.start()
