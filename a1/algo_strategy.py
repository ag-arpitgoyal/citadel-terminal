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
        self.side_breach_history = []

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

        self.starter_strategy(game_state)

        game_state.submit_turn()


    """
    NOTE: All the methods after this point are part of the sample starter-algo
    strategy and can safely be replaced for your custom algo.
    """

    def starter_strategy(self, game_state):
        """
        Requested strategy:
        - Defense uses only turrets + corner walls.
        - Keep 5 walls on each corner and keep rebuilding/upgrading them.
        - Increase turret coverage as SP grows.
        - Attack only with demolisher bursts of 3-4 units.
        - Choose the launch lane with least protection and bias towards lanes
          that pass near non-attacking enemy structures (walls/supports).
        """
        self.maintain_corner_walls(game_state)
        self.build_progressive_turrets(game_state)
        self.build_adaptive_front_turrets(game_state)
        self.reinforce_repeatedly_attacked_side(game_state)
        self.upgrade_key_turrets(game_state)
        self.launch_demolisher_burst(game_state)

    def reserved_attack_columns(self):
        return {6, 13, 21}

    def filter_turret_locations(self, locations):
        blocked_columns = self.reserved_attack_columns()
        filtered = []
        seen = set()
        for x, y in locations:
            if x in blocked_columns:
                continue
            key = (x, y)
            if key in seen:
                continue
            seen.add(key)
            filtered.append([x, y])
        return filtered

    def maintain_corner_walls(self, game_state):
        left_corner_walls = [[0, 13], [1, 13], [2, 13]]
        right_corner_walls = [[27, 13], [26, 13], [25, 13]]
        corner_walls = left_corner_walls + right_corner_walls

        game_state.attempt_spawn(WALL, corner_walls)

        if game_state.get_resource(SP) >= 10:
            game_state.attempt_upgrade(corner_walls)

    def build_progressive_turrets(self, game_state):
        current_sp = game_state.get_resource(SP)

        left_chunk_base = [[2, 12], [4, 11], [7, 10], [8, 12]]
        right_chunk_base = [[25, 12], [23, 11], [20, 10], [19, 12]]
        front_chunk_base = [[10, 12], [12, 11], [15, 11], [17, 12], [11, 13], [16, 13]]

        left_chunk_growth = [[1, 12], [5, 10], [8, 10], [3, 11], [9, 13]]
        right_chunk_growth = [[26, 12], [22, 10], [19, 10], [24, 11], [18, 13]]
        front_chunk_growth = [[9, 11], [11, 10], [16, 10], [18, 11], [12, 13], [15, 13]]

        tier_1 = self.filter_turret_locations(left_chunk_base + right_chunk_base + front_chunk_base)
        game_state.attempt_spawn(TURRET, tier_1)

        if current_sp >= 8 or game_state.turn_number >= 6:
            tier_2 = self.filter_turret_locations(left_chunk_growth + right_chunk_growth)
            game_state.attempt_spawn(TURRET, tier_2)

        if current_sp >= 14 or game_state.turn_number >= 10:
            tier_3 = self.filter_turret_locations(front_chunk_growth)
            game_state.attempt_spawn(TURRET, tier_3)

        if current_sp >= 20 or game_state.turn_number >= 14:
            bonus_chunks = [[0, 12], [27, 12], [5, 9], [22, 9], [14, 10], [12, 10], [10, 13], [17, 13]]
            tier_4 = self.filter_turret_locations(bonus_chunks)
            game_state.attempt_spawn(TURRET, tier_4)

    def build_adaptive_front_turrets(self, game_state):
        adaptive_targets = []

        recent_breaches = self.scored_on_locations[-8:]
        for location in recent_breaches:
            x, y = location
            y_front = min(y + 1, 13)
            candidate_cells = [[x, y_front], [x - 1, y_front], [x + 1, y_front]]
            for cell in candidate_cells:
                if game_state.game_map.in_arena_bounds(cell) and cell[1] < game_state.HALF_ARENA:
                    adaptive_targets.append(cell)

        enemy_pressure_cells = self.get_high_pressure_front_cells(game_state)
        adaptive_targets.extend(enemy_pressure_cells)

        unique_targets = []
        seen = set()
        for x, y in adaptive_targets:
            key = (x, y)
            if key not in seen:
                seen.add(key)
                unique_targets.append([x, y])

        adaptive_targets = self.filter_turret_locations(unique_targets)
        game_state.attempt_spawn(TURRET, adaptive_targets)

    def reinforce_repeatedly_attacked_side(self, game_state):
        recent_sides = self.side_breach_history[-20:]
        if not recent_sides:
            return

        left_hits = recent_sides.count("left")
        right_hits = recent_sides.count("right")

        side_gap = abs(left_hits - right_hits)
        if side_gap < 2:
            return

        heavy_side = "left" if left_hits > right_hits else "right"

        left_reinforcements = [
            [0, 12], [1, 11], [2, 11], [3, 10], [4, 10], [5, 11], [7, 12], [8, 11]
        ]
        right_reinforcements = [
            [27, 12], [26, 11], [25, 11], [24, 10], [23, 10], [22, 11], [20, 12], [19, 11]
        ]

        if heavy_side == "left":
            reinforcement_targets = left_reinforcements
        else:
            reinforcement_targets = right_reinforcements

        if side_gap >= 4:
            deep_left = [[2, 10], [4, 9], [7, 9], [9, 11]]
            deep_right = [[25, 10], [23, 9], [20, 9], [18, 11]]
            reinforcement_targets += deep_left if heavy_side == "left" else deep_right

        reinforcement_targets = self.filter_turret_locations(reinforcement_targets)
        game_state.attempt_spawn(TURRET, reinforcement_targets)

    def upgrade_key_turrets(self, game_state):
        turret_upgrade_priority = [
            [12, 11], [15, 11], [10, 12], [17, 12],
            [4, 11], [23, 11], [7, 10], [20, 10],
            [2, 12], [25, 12], [6, 12], [21, 12]
        ]

        if game_state.get_resource(SP) >= 6:
            game_state.attempt_upgrade(turret_upgrade_priority)

    def launch_demolisher_burst(self, game_state):
        affordable_demolishers = game_state.number_affordable(DEMOLISHER)
        if affordable_demolishers < 1:
            return

        candidate_spawns = [
            [13, 0], [14, 0], [12, 1], [15, 1],
            [10, 3], [17, 3], [7, 6], [20, 6],
            [3, 10], [24, 10]
        ]

        valid_spawns = [loc for loc in candidate_spawns if game_state.can_spawn(DEMOLISHER, loc)]
        if not valid_spawns:
            return

        lane_analysis = [(loc, self.demolisher_lane_score(game_state, loc)) for loc in valid_spawns]
        best_spawn, best_score = max(lane_analysis, key=lambda item: item[1])

        burst_size = self.choose_demolisher_count(game_state, affordable_demolishers, best_score)
        if burst_size > 0:
            game_state.attempt_spawn(DEMOLISHER, best_spawn, burst_size)

    def choose_demolisher_count(self, game_state, affordable_demolishers, lane_score):
        if affordable_demolishers >= 4 and lane_score >= 8:
            return 4
        if affordable_demolishers >= 3 and lane_score >= 5:
            return 3
        if affordable_demolishers >= 2 and lane_score >= 2 and game_state.turn_number % 3 == 0:
            return 2
        if affordable_demolishers >= 1 and lane_score >= 1 and game_state.turn_number % 5 == 0:
            return 1
        return 0

    def demolisher_lane_score(self, game_state, spawn_location):
        path = game_state.find_path_to_edge(spawn_location)
        if not path:
            return -10**9

        threat_score = 0
        gap_score = 0
        non_attacking_structure_score = 0
        min_turret_distance = 999

        enemy_turrets = []
        for location in game_state.game_map:
            for unit in game_state.game_map[location]:
                if unit.player_index == 1 and unit.unit_type == TURRET:
                    enemy_turrets.append([unit.x, unit.y])

        for path_location in path:
            threat_score += len(game_state.get_attackers(path_location, 0))

            if path_location[1] >= game_state.HALF_ARENA:
                nearby_enemy_structures = 0
                nearby_cells = game_state.game_map.get_locations_in_range(path_location, 2.5)
                for nearby in nearby_cells:
                    for unit in game_state.game_map[nearby]:
                        if unit.player_index == 1 and unit.stationary:
                            nearby_enemy_structures += 1
                            if unit.damage_i + unit.damage_f == 0:
                                non_attacking_structure_score += 1
                gap_score += max(0, 4 - nearby_enemy_structures)

            for turret_location in enemy_turrets:
                dist = game_state.game_map.distance_between_locations(path_location, turret_location)
                if dist < min_turret_distance:
                    min_turret_distance = dist

        if min_turret_distance == 999:
            min_turret_distance = 10

        return (2.2 * gap_score) + (2.8 * min_turret_distance) + (0.6 * non_attacking_structure_score) - (2.5 * threat_score)

    def get_high_pressure_front_cells(self, game_state):
        pressure_cells = []
        for location in game_state.game_map:
            x, y = location
            if y < game_state.HALF_ARENA:
                continue

            enemy_mobile_count = 0
            for unit in game_state.game_map[location]:
                if unit.player_index == 1 and not unit.stationary:
                    enemy_mobile_count += 1

            if enemy_mobile_count > 0:
                mirror_y = max(10, 13 - (y - 14))
                pressure_cells.append([x, mirror_y])
                pressure_cells.append([x - 1, mirror_y])
                pressure_cells.append([x + 1, mirror_y])

        valid_cells = []
        blocked_columns = self.reserved_attack_columns()
        for cell in pressure_cells:
            if game_state.game_map.in_arena_bounds(cell) and cell[1] < game_state.HALF_ARENA and cell[0] not in blocked_columns:
                valid_cells.append(cell)
        return valid_cells

    def build_defences(self, game_state):
        """
        Build basic defenses using hardcoded locations.
        Remember to defend corners and avoid placing units in the front where enemy demolishers can attack them.
        """
        # Useful tool for setting up your base locations: https://www.kevinbai.design/terminal-map-maker
        # More community tools available at: https://terminal.c1games.com/rules#Download

        # Place turrets that attack enemy units
        turret_locations = [[0, 13], [27, 13], [8, 11], [19, 11], [13, 11], [14, 11]]
        # attempt_spawn will try to spawn units if we have resources, and will check if a blocking unit is already there
        game_state.attempt_spawn(TURRET, turret_locations)
        
        # Place walls in front of turrets to soak up damage for them
        wall_locations = [[8, 12], [19, 12]]
        game_state.attempt_spawn(WALL, wall_locations)
        # upgrade walls so they soak more damage
        game_state.attempt_upgrade(wall_locations)

    def build_reactive_defense(self, game_state):
        """
        This function builds reactive defenses based on where the enemy scored on us from.
        We can track where the opponent scored by looking at events in action frames 
        as shown in the on_action_frame function
        """
        for location in self.scored_on_locations:
            # Build turret one space above so that it doesn't block our own edge spawn locations
            build_location = [location[0], location[1]+1]
            game_state.attempt_spawn(TURRET, build_location)

    def stall_with_interceptors(self, game_state):
        """
        Send out interceptors at random locations to defend our base from enemy moving units.
        """
        # We can spawn moving units on our edges so a list of all our edge locations
        friendly_edges = game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_LEFT) + game_state.game_map.get_edge_locations(game_state.game_map.BOTTOM_RIGHT)
        
        # Remove locations that are blocked by our own structures 
        # since we can't deploy units there.
        deploy_locations = self.filter_blocked_locations(friendly_edges, game_state)
        
        # While we have remaining MP to spend lets send out interceptors randomly.
        while game_state.get_resource(MP) >= game_state.type_cost(INTERCEPTOR)[MP] and len(deploy_locations) > 0:
            # Choose a random deploy location.
            deploy_index = random.randint(0, len(deploy_locations) - 1)
            deploy_location = deploy_locations[deploy_index]
            
            game_state.attempt_spawn(INTERCEPTOR, deploy_location)
            """
            We don't have to remove the location since multiple mobile 
            units can occupy the same space.
            """

    def demolisher_line_strategy(self, game_state):
        """
        Build a line of the cheapest stationary unit so our demolisher can attack from long range.
        """
        # First let's figure out the cheapest unit
        # We could just check the game rules, but this demonstrates how to use the GameUnit class
        stationary_units = [WALL, TURRET, SUPPORT]
        cheapest_unit = WALL
        for unit in stationary_units:
            unit_class = gamelib.GameUnit(unit, game_state.config)
            if unit_class.cost[game_state.MP] < gamelib.GameUnit(cheapest_unit, game_state.config).cost[game_state.MP]:
                cheapest_unit = unit

        # Now let's build out a line of stationary units. This will prevent our demolisher from running into the enemy base.
        # Instead they will stay at the perfect distance to attack the front two rows of the enemy base.
        for x in range(27, 5, -1):
            game_state.attempt_spawn(cheapest_unit, [x, 11])

        # Now spawn demolishers next to the line
        # By asking attempt_spawn to spawn 1000 units, it will essentially spawn as many as we have resources for
        game_state.attempt_spawn(DEMOLISHER, [24, 10], 1000)

    def least_damage_spawn_location(self, game_state, location_options):
        """
        This function will help us guess which location is the safest to spawn moving units from.
        It gets the path the unit will take then checks locations on that path to 
        estimate the path's damage risk.
        """
        damages = []
        # Get the damage estimate each path will take
        for location in location_options:
            path = game_state.find_path_to_edge(location)
            damage = 0
            for path_location in path:
                # Get number of enemy turrets that can attack each location and multiply by turret damage
                damage += len(game_state.get_attackers(path_location, 0)) * gamelib.GameUnit(TURRET, game_state.config).damage_i
            damages.append(damage)
        
        # Now just return the location that takes the least damage
        return location_options[damages.index(min(damages))]

    def detect_enemy_unit(self, game_state, unit_type=None, valid_x = None, valid_y = None):
        total_units = 0
        for location in game_state.game_map:
            if game_state.contains_stationary_unit(location):
                for unit in game_state.game_map[location]:
                    if unit.player_index == 1 and (unit_type is None or unit.unit_type == unit_type) and (valid_x is None or location[0] in valid_x) and (valid_y is None or location[1] in valid_y):
                        total_units += 1
        return total_units
        
    def filter_blocked_locations(self, locations, game_state):
        filtered = []
        for location in locations:
            if not game_state.contains_stationary_unit(location):
                filtered.append(location)
        return filtered

    def on_action_frame(self, turn_string):
        """
        This is the action frame of the game. This function could be called 
        hundreds of times per turn and could slow the algo down so avoid putting slow code here.
        Processing the action frames is complicated so we only suggest it if you have time and experience.
        Full doc on format of a game frame at in json-docs.html in the root of the Starterkit.
        """
        # Let's record at what position we get scored on
        state = json.loads(turn_string)
        events = state["events"]
        breaches = events["breach"]
        for breach in breaches:
            location = breach[0]
            unit_owner_self = True if breach[4] == 1 else False
            # When parsing the frame data directly, 
            # 1 is integer for yourself, 2 is opponent (StarterKit code uses 0, 1 as player_index instead)
            if not unit_owner_self:
                gamelib.debug_write("Got scored on at: {}".format(location))
                self.scored_on_locations.append(location)
                breach_side = "left" if location[0] < 14 else "right"
                self.side_breach_history.append(breach_side)
                if len(self.side_breach_history) > 80:
                    self.side_breach_history = self.side_breach_history[-80:]
                gamelib.debug_write("All locations: {}".format(self.scored_on_locations))


if __name__ == "__main__":
    algo = AlgoStrategy()
    algo.start()
