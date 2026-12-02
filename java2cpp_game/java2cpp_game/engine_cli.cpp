#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

constexpr int kArenaSize = 28;
constexpr int kHalfArena = kArenaSize / 2;
constexpr int kMaxFrames = 256;
constexpr double kUnitRadius = 0.01;
constexpr double kInitialPlayerHealth = 30.0;

enum class PlayerId { P1 = 0, P2 = 1 };
enum class Axis { None = 0, Horizontal = 1, Vertical = 2 };
enum class TargetEdge { TopRight = 0, TopLeft = 1, BottomLeft = 2, BottomRight = 3 };
enum class StructureType { Wall, Support, Turret };
enum class MobileType { Scout, Emp, Scrambler };

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

struct StructureStats {
    double health = 0.0;
    double attack_range = 0.0;
    double attack_damage_walker = 0.0;
    double shield_range = 0.0;
    double shield_amount = 0.0;
};

struct MobileStats {
    double health = 0.0;
    double attack_range = 0.0;
    double attack_damage_tower = 0.0;
    double attack_damage_walker = 0.0;
    double speed = 0.0;
    double breach_damage = 1.0;
    double self_destruct_range = 1.5;
    double self_destruct_damage_tower = 0.0;
    double self_destruct_damage_walker = 0.0;
    int self_destruct_min_steps = 5;
};

StructureStats structure_stats(StructureType type, bool upgraded) {
    switch (type) {
        case StructureType::Wall:
            return StructureStats{upgraded ? 120.0 : 60.0, 0.0, 0.0, 0.0, 0.0};
        case StructureType::Support:
            return StructureStats{30.0, 0.0, 0.0, upgraded ? 7.0 : 3.5, upgraded ? 4.0 : 0.0};
        case StructureType::Turret:
            return StructureStats{
                75.0,
                3.5,
                upgraded ? 32.0 : 16.0,
                0.0,
                0.0,
            };
    }
    return {};
}

MobileStats mobile_stats(MobileType type) {
    switch (type) {
        case MobileType::Scout:
            return MobileStats{15.0, 3.5, 2.0, 2.0, 1.0, 1.0, 1.5, 15.0, 15.0, 5};
        case MobileType::Emp:
            return MobileStats{5.0, 4.5, 8.0, 8.0, 0.5, 1.0, 1.5, 5.0, 5.0, 5};
        case MobileType::Scrambler:
            return MobileStats{40.0, 4.5, 0.0, 20.0, 0.25, 1.0, 1.5, 40.0, 40.0, 5};
    }
    return {};
}

struct Structure {
    StructureType type = StructureType::Wall;
    PlayerId owner = PlayerId::P1;
    Position pos;
    bool upgraded = false;
    double health = 0.0;
    int creation_order = 0;
    std::unordered_set<int> shielded_mobile_ids;
};

struct Mobile {
    MobileType type = MobileType::Scout;
    PlayerId owner = PlayerId::P1;
    Position pos;
    TargetEdge target_edge = TargetEdge::TopRight;
    Axis previous_axis = Axis::None;
    double health = 0.0;
    double shield = 0.0;
    double move_progress = 0.0;
    int steps_moved = 0;
    int creation_order = 0;
    bool breached = false;
    bool self_destructed = false;
    bool finished_navigating = false;
    bool reached_target = false;
};

struct Deployment {
    MobileType type = MobileType::Scout;
    int count = 1;
    Position pos;
};

struct ScenarioInput {
    double p1_health = kInitialPlayerHealth;
    double p2_health = kInitialPlayerHealth;
    std::vector<Structure> p1_structures;
    std::vector<Structure> p2_structures;
    std::vector<Deployment> p1_deployments;
    std::vector<Deployment> p2_deployments;
};

struct SimulationResult {
    double p1_health = kInitialPlayerHealth;
    double p2_health = kInitialPlayerHealth;
    int p1_breaches = 0;
    int p2_breaches = 0;
    int p1_remaining_mobiles = 0;
    int p2_remaining_mobiles = 0;
    int remaining_structures = 0;
    int frames = 0;
    std::vector<Structure> structures;
};

double squared_distance(const Position& a, const Position& b) {
    const double dx = static_cast<double>(a.x - b.x);
    const double dy = static_cast<double>(a.y - b.y);
    return dx * dx + dy * dy;
}

bool in_arena_bounds(const Position& location) {
    if (location.x < 0 || location.y < 0 || location.x >= kArenaSize || location.y >= kArenaSize) {
        return false;
    }
    const int row_size_top = location.y + 1;
    const int start_x_top = kHalfArena - row_size_top;
    const int end_x_top = start_x_top + (2 * row_size_top) - 1;
    const bool top_half = (location.y < kHalfArena) && (location.x >= start_x_top) && (location.x <= end_x_top);

    const int row_size_bottom = (kArenaSize - 1 - location.y) + 1;
    const int start_x_bottom = kHalfArena - row_size_bottom;
    const int end_x_bottom = start_x_bottom + (2 * row_size_bottom) - 1;
    const bool bottom_half =
        (location.y >= kHalfArena) && (location.x >= start_x_bottom) && (location.x <= end_x_bottom);

    return top_half || bottom_half;
}

std::array<std::vector<Position>, 4> make_edges() {
    std::array<std::vector<Position>, 4> edges;
    for (int num = 0; num < kHalfArena; ++num) {
        edges[0].push_back(Position{kHalfArena + num, kArenaSize - 1 - num});
        edges[1].push_back(Position{kHalfArena - 1 - num, kArenaSize - 1 - num});
        edges[2].push_back(Position{kHalfArena - 1 - num, num});
        edges[3].push_back(Position{kHalfArena + num, num});
    }
    return edges;
}

const std::array<std::vector<Position>, 4>& edges() {
    static const auto value = make_edges();
    return value;
}

bool is_on_target_edge(const Position& pos, TargetEdge edge) {
    const auto& edge_positions = edges()[static_cast<int>(edge)];
    return std::find(edge_positions.begin(), edge_positions.end(), pos) != edge_positions.end();
}

TargetEdge target_edge_for_spawn(const Position& start) {
    const bool left = start.x < kHalfArena;
    const bool bottom = start.y < kHalfArena;
    if (left && bottom) {
        return TargetEdge::TopRight;
    }
    if (!left && bottom) {
        return TargetEdge::TopLeft;
    }
    if (left) {
        return TargetEdge::BottomRight;
    }
    return TargetEdge::BottomLeft;
}

std::vector<Position> neighbors(const Position& location) {
    return {
        Position{location.x, location.y + 1},
        Position{location.x, location.y - 1},
        Position{location.x + 1, location.y},
        Position{location.x - 1, location.y},
    };
}

struct PathNode {
    bool blocked = false;
    bool visited_idealness = false;
    bool visited_validate = false;
    int pathlength = -1;
};

std::array<std::array<PathNode, kArenaSize>, kArenaSize> make_path_grid(
    const std::vector<Structure>& structures,
    const Position& start
) {
    std::array<std::array<PathNode, kArenaSize>, kArenaSize> grid{};
    for (const Structure& structure : structures) {
        if (structure.health > 0.0 && !(structure.pos == start)) {
            grid[static_cast<std::size_t>(structure.pos.x)][static_cast<std::size_t>(structure.pos.y)].blocked = true;
        }
    }
    return grid;
}

int idealness_score(const Position& location, TargetEdge edge) {
    if (is_on_target_edge(location, edge)) {
        return std::numeric_limits<int>::max();
    }

    int score = 0;
    if (edge == TargetEdge::TopRight || edge == TargetEdge::TopLeft) {
        score += kArenaSize * location.y;
    } else {
        score += kArenaSize * (kArenaSize - 1 - location.y);
    }
    if (edge == TargetEdge::TopRight || edge == TargetEdge::BottomRight) {
        score += location.x;
    } else {
        score += (kArenaSize - 1 - location.x);
    }
    return score;
}

Position ideal_tile_search(
    std::array<std::array<PathNode, kArenaSize>, kArenaSize>& grid,
    const Position& start,
    TargetEdge edge
) {
    std::queue<Position> q;
    q.push(start);
    grid[static_cast<std::size_t>(start.x)][static_cast<std::size_t>(start.y)].visited_idealness = true;
    Position best = start;
    int best_score = idealness_score(start, edge);

    while (!q.empty()) {
        const Position current = q.front();
        q.pop();
        for (const Position& next : neighbors(current)) {
            if (!in_arena_bounds(next)) {
                continue;
            }
            PathNode& node = grid[static_cast<std::size_t>(next.x)][static_cast<std::size_t>(next.y)];
            if (node.blocked) {
                continue;
            }
            const int score = idealness_score(next, edge);
            if (score > best_score) {
                best_score = score;
                best = next;
            }
            if (!node.visited_idealness) {
                node.visited_idealness = true;
                q.push(next);
            }
        }
    }
    return best;
}

void validate_path_grid(
    std::array<std::array<PathNode, kArenaSize>, kArenaSize>& grid,
    const Position& ideal,
    TargetEdge edge
) {
    std::queue<Position> q;
    if (is_on_target_edge(ideal, edge)) {
        for (const Position& pos : edges()[static_cast<int>(edge)]) {
            PathNode& node = grid[static_cast<std::size_t>(pos.x)][static_cast<std::size_t>(pos.y)];
            node.pathlength = 0;
            node.visited_validate = true;
            q.push(pos);
        }
    } else {
        PathNode& node = grid[static_cast<std::size_t>(ideal.x)][static_cast<std::size_t>(ideal.y)];
        node.pathlength = 0;
        node.visited_validate = true;
        q.push(ideal);
    }

    while (!q.empty()) {
        const Position current = q.front();
        q.pop();
        const PathNode& current_node = grid[static_cast<std::size_t>(current.x)][static_cast<std::size_t>(current.y)];
        for (const Position& next : neighbors(current)) {
            if (!in_arena_bounds(next)) {
                continue;
            }
            PathNode& node = grid[static_cast<std::size_t>(next.x)][static_cast<std::size_t>(next.y)];
            if (node.blocked || node.visited_validate) {
                continue;
            }
            node.pathlength = current_node.pathlength + 1;
            node.visited_validate = true;
            q.push(next);
        }
    }
}

bool better_direction(
    const Position& current,
    const Position& contender,
    const Position& incumbent,
    Axis previous_axis,
    TargetEdge edge
) {
    if (previous_axis == Axis::Horizontal) {
        const bool contender_changes_axis = contender.x == current.x;
        const bool incumbent_changes_axis = incumbent.x == current.x;
        if (contender_changes_axis != incumbent_changes_axis) {
            return contender_changes_axis;
        }
    } else if (previous_axis == Axis::Vertical) {
        const bool contender_changes_axis = contender.y == current.y;
        const bool incumbent_changes_axis = incumbent.y == current.y;
        if (contender_changes_axis != incumbent_changes_axis) {
            return contender_changes_axis;
        }
    } else {
        const bool contender_vertical = contender.y != current.y;
        const bool incumbent_vertical = incumbent.y != current.y;
        if (contender_vertical != incumbent_vertical) {
            return contender_vertical;
        }
    }

    const bool prefer_right = edge == TargetEdge::TopRight || edge == TargetEdge::BottomRight;
    const bool prefer_up = edge == TargetEdge::TopRight || edge == TargetEdge::TopLeft;

    if (contender.x != incumbent.x) {
        return prefer_right ? contender.x > incumbent.x : contender.x < incumbent.x;
    }
    if (contender.y != incumbent.y) {
        return prefer_up ? contender.y > incumbent.y : contender.y < incumbent.y;
    }
    return false;
}

Position choose_next_move(
    const Position& current,
    Axis previous_axis,
    TargetEdge edge,
    const std::vector<Structure>& structures
) {
    auto grid = make_path_grid(structures, current);
    const Position ideal = ideal_tile_search(grid, current, edge);
    validate_path_grid(grid, ideal, edge);

    Position best = current;
    int best_length = grid[static_cast<std::size_t>(current.x)][static_cast<std::size_t>(current.y)].pathlength;
    for (const Position& next : neighbors(current)) {
        if (!in_arena_bounds(next)) {
            continue;
        }
        const PathNode& node = grid[static_cast<std::size_t>(next.x)][static_cast<std::size_t>(next.y)];
        if (node.blocked || node.pathlength < 0) {
            continue;
        }
        if (best_length < 0 || node.pathlength < best_length) {
            best = next;
            best_length = node.pathlength;
        } else if (node.pathlength == best_length && better_direction(current, next, best, previous_axis, edge)) {
            best = next;
        }
    }
    return best;
}

bool apply_damage(double& health, double& shield, double damage) {
    if (shield > 0.0) {
        const double absorbed = std::min(shield, damage);
        shield -= absorbed;
        damage -= absorbed;
    }
    if (damage > 0.0) {
        const double old = health;
        health -= damage;
        return health <= 0.001 && old > 0.0;
    }
    return false;
}

struct StructureRef {
    int index = -1;
};

struct MobileRef {
    int index = -1;
};

std::optional<MobileRef> pick_turret_target(
    const Structure& turret,
    PlayerId target_owner,
    const std::vector<Mobile>& mobiles
) {
    std::optional<MobileRef> best;
    double best_distance = std::numeric_limits<double>::max();
    double best_health = std::numeric_limits<double>::max();
    double best_dist_to_start = std::numeric_limits<double>::max();
    double best_dist_to_center = -1.0;
    int best_creation = -1;

    for (int i = 0; i < static_cast<int>(mobiles.size()); ++i) {
        const Mobile& mobile = mobiles[static_cast<std::size_t>(i)];
        if (mobile.owner != target_owner || mobile.breached || mobile.self_destructed || mobile.health <= 0.0) {
            continue;
        }
        const double effective = structure_stats(StructureType::Turret, turret.upgraded).attack_range + kUnitRadius;
        const double distance = std::sqrt(squared_distance(turret.pos, mobile.pos));
        if (distance > effective + 1e-9) {
            continue;
        }
        const double hp = mobile.health + mobile.shield;
        const double start_pos = target_owner == PlayerId::P1 ? 0.0 : 28.0;
        const double dist_to_start = std::abs(static_cast<double>(mobile.pos.y) - start_pos);
        const double dist_to_center = std::abs(static_cast<double>(mobile.pos.x) - 13.5);

        const bool better =
            !best.has_value() ||
            distance < best_distance ||
            (distance == best_distance && hp < best_health) ||
            (distance == best_distance && hp == best_health && dist_to_start < best_dist_to_start) ||
            (distance == best_distance && hp == best_health && dist_to_start == best_dist_to_start && dist_to_center > best_dist_to_center) ||
            (distance == best_distance && hp == best_health && dist_to_start == best_dist_to_start &&
             dist_to_center == best_dist_to_center && mobile.creation_order > best_creation);

        if (better) {
            best = MobileRef{i};
            best_distance = distance;
            best_health = hp;
            best_dist_to_start = dist_to_start;
            best_dist_to_center = dist_to_center;
            best_creation = mobile.creation_order;
        }
    }

    return best;
}

std::optional<StructureRef> pick_mobile_structure_target(
    const Mobile& attacker,
    PlayerId target_owner,
    const std::vector<Structure>& structures
) {
    std::optional<StructureRef> best;
    double best_distance = std::numeric_limits<double>::max();
    double best_health = std::numeric_limits<double>::max();
    double best_dist_to_start = std::numeric_limits<double>::max();
    double best_dist_to_center = -1.0;
    int best_creation = -1;
    const MobileStats stats = mobile_stats(attacker.type);

    for (int i = 0; i < static_cast<int>(structures.size()); ++i) {
        const Structure& structure = structures[static_cast<std::size_t>(i)];
        if (structure.owner != target_owner || structure.health <= 0.0) {
            continue;
        }
        const double distance = std::sqrt(squared_distance(attacker.pos, structure.pos));
        if (distance > stats.attack_range + kUnitRadius + 1e-9) {
            continue;
        }
        const double start_pos = attacker.owner == PlayerId::P1 ? 0.0 : 28.0;
        const double dist_to_start = std::abs(static_cast<double>(structure.pos.y) - start_pos);
        const double dist_to_center = std::abs(static_cast<double>(structure.pos.x) - 13.5);

        const bool better =
            !best.has_value() ||
            distance < best_distance ||
            (distance == best_distance && structure.health < best_health) ||
            (distance == best_distance && structure.health == best_health && dist_to_start < best_dist_to_start) ||
            (distance == best_distance && structure.health == best_health && dist_to_start == best_dist_to_start &&
             dist_to_center > best_dist_to_center) ||
            (distance == best_distance && structure.health == best_health && dist_to_start == best_dist_to_start &&
             dist_to_center == best_dist_to_center && structure.creation_order > best_creation);

        if (better) {
            best = StructureRef{i};
            best_distance = distance;
            best_health = structure.health;
            best_dist_to_start = dist_to_start;
            best_dist_to_center = dist_to_center;
            best_creation = structure.creation_order;
        }
    }

    return best;
}

std::optional<MobileRef> pick_mobile_mobile_target(
    const Mobile& attacker,
    PlayerId target_owner,
    const std::vector<Mobile>& mobiles
) {
    std::optional<MobileRef> best;
    double best_distance = std::numeric_limits<double>::max();
    double best_health = std::numeric_limits<double>::max();
    double best_dist_to_start = std::numeric_limits<double>::max();
    double best_dist_to_center = -1.0;
    int best_creation = -1;
    const MobileStats stats = mobile_stats(attacker.type);

    for (int i = 0; i < static_cast<int>(mobiles.size()); ++i) {
        const Mobile& mobile = mobiles[static_cast<std::size_t>(i)];
        if (mobile.owner != target_owner || mobile.breached || mobile.self_destructed || mobile.health <= 0.0) {
            continue;
        }
        const double distance = std::sqrt(squared_distance(attacker.pos, mobile.pos));
        if (distance > stats.attack_range + kUnitRadius + 1e-9) {
            continue;
        }
        const double hp = mobile.health + mobile.shield;
        const double start_pos = attacker.owner == PlayerId::P1 ? 0.0 : 28.0;
        const double dist_to_start = std::abs(static_cast<double>(mobile.pos.y) - start_pos);
        const double dist_to_center = std::abs(static_cast<double>(mobile.pos.x) - 13.5);

        const bool better =
            !best.has_value() ||
            distance < best_distance ||
            (distance == best_distance && hp < best_health) ||
            (distance == best_distance && hp == best_health && dist_to_start < best_dist_to_start) ||
            (distance == best_distance && hp == best_health && dist_to_start == best_dist_to_start && dist_to_center > best_dist_to_center) ||
            (distance == best_distance && hp == best_health && dist_to_start == best_dist_to_start &&
             dist_to_center == best_dist_to_center && mobile.creation_order > best_creation);

        if (better) {
            best = MobileRef{i};
            best_distance = distance;
            best_health = hp;
            best_dist_to_start = dist_to_start;
            best_dist_to_center = dist_to_center;
            best_creation = mobile.creation_order;
        }
    }

    return best;
}

SimulationResult simulate(const ScenarioInput& input) {
    std::vector<Structure> structures;
    structures.reserve(input.p1_structures.size() + input.p2_structures.size());
    structures.insert(structures.end(), input.p1_structures.begin(), input.p1_structures.end());
    structures.insert(structures.end(), input.p2_structures.begin(), input.p2_structures.end());

    std::vector<Mobile> mobiles;
    int next_creation_order = static_cast<int>(structures.size()) + 1;

    auto spawn_deployments = [&](PlayerId owner, const std::vector<Deployment>& deployments) {
        for (const Deployment& deployment : deployments) {
            const MobileStats stats = mobile_stats(deployment.type);
            for (int i = 0; i < deployment.count; ++i) {
                mobiles.push_back(Mobile{
                    deployment.type,
                    owner,
                    deployment.pos,
                    target_edge_for_spawn(deployment.pos),
                    Axis::None,
                    stats.health,
                    0.0,
                    0.0,
                    0,
                    next_creation_order++,
                    false,
                    false,
                    false,
                    false,
                });
            }
        }
    };

    spawn_deployments(PlayerId::P1, input.p1_deployments);
    spawn_deployments(PlayerId::P2, input.p2_deployments);

    SimulationResult result;
    result.p1_health = input.p1_health;
    result.p2_health = input.p2_health;

    for (int frame = 0; frame < kMaxFrames; ++frame) {
        result.frames = frame + 1;
        bool any_active = false;
        for (const Mobile& mobile : mobiles) {
            if (!mobile.breached && !mobile.self_destructed && mobile.health > 0.0) {
                any_active = true;
                break;
            }
        }
        if (!any_active) {
            break;
        }

        for (Mobile& mobile : mobiles) {
            if (mobile.breached || mobile.self_destructed || mobile.health <= 0.0) {
                continue;
            }
            const MobileStats stats = mobile_stats(mobile.type);
            mobile.move_progress += stats.speed;
            if (mobile.move_progress < 0.9999) {
                continue;
            }
            mobile.move_progress -= 1.0;

            const Position next = choose_next_move(mobile.pos, mobile.previous_axis, mobile.target_edge, structures);
            if (next == mobile.pos) {
                mobile.finished_navigating = true;
                mobile.reached_target = is_on_target_edge(mobile.pos, mobile.target_edge);
            } else {
                mobile.finished_navigating = false;
                mobile.reached_target = false;
                mobile.previous_axis = next.x == mobile.pos.x ? Axis::Vertical : Axis::Horizontal;
                mobile.pos = next;
                mobile.steps_moved += 1;
            }
        }

        for (Structure& structure : structures) {
            if (structure.type != StructureType::Support || structure.health <= 0.0) {
                continue;
            }
            const StructureStats stats = structure_stats(StructureType::Support, structure.upgraded);
            if (stats.shield_amount <= 0.0) {
                continue;
            }
            const double range_sq = (stats.shield_range + kUnitRadius) * (stats.shield_range + kUnitRadius);
            for (Mobile& mobile : mobiles) {
                if (mobile.owner != structure.owner || mobile.breached || mobile.self_destructed || mobile.health <= 0.0) {
                    continue;
                }
                if (structure.shielded_mobile_ids.contains(mobile.creation_order)) {
                    continue;
                }
                if (squared_distance(structure.pos, mobile.pos) <= range_sq + 1e-9) {
                    mobile.shield += stats.shield_amount;
                    structure.shielded_mobile_ids.insert(mobile.creation_order);
                }
            }
        }

        for (Mobile& mobile : mobiles) {
            if (mobile.breached || mobile.self_destructed || mobile.health <= 0.0) {
                continue;
            }
            if (mobile.finished_navigating && mobile.reached_target) {
                mobile.breached = true;
                if (mobile.owner == PlayerId::P1) {
                    result.p1_breaches += 1;
                    result.p2_health -= mobile_stats(mobile.type).breach_damage;
                } else {
                    result.p2_breaches += 1;
                    result.p1_health -= mobile_stats(mobile.type).breach_damage;
                }
            }
        }

        for (Mobile& mobile : mobiles) {
            if (mobile.breached || mobile.self_destructed || mobile.health <= 0.0) {
                continue;
            }
            const MobileStats stats = mobile_stats(mobile.type);
            if (!mobile.finished_navigating || mobile.reached_target || mobile.steps_moved < stats.self_destruct_min_steps) {
                continue;
            }
            mobile.self_destructed = true;
            const PlayerId target_owner = mobile.owner == PlayerId::P1 ? PlayerId::P2 : PlayerId::P1;
            const double range_sq = (stats.self_destruct_range + kUnitRadius) * (stats.self_destruct_range + kUnitRadius);

            for (Structure& structure : structures) {
                if (structure.owner != target_owner || structure.health <= 0.0) {
                    continue;
                }
                if (squared_distance(mobile.pos, structure.pos) <= range_sq + 1e-9) {
                    double dummy_shield = 0.0;
                    apply_damage(structure.health, dummy_shield, stats.self_destruct_damage_tower);
                }
            }
            for (Mobile& target : mobiles) {
                if (target.owner != target_owner || target.breached || target.self_destructed || target.health <= 0.0) {
                    continue;
                }
                if (squared_distance(mobile.pos, target.pos) <= range_sq + 1e-9) {
                    apply_damage(target.health, target.shield, stats.self_destruct_damage_walker);
                }
            }
        }

        struct AttackOrderItem {
            bool is_structure = false;
            int index = -1;
            int creation_order = 0;
        };
        std::vector<AttackOrderItem> attack_order;
        for (int i = 0; i < static_cast<int>(structures.size()); ++i) {
            if (structures[static_cast<std::size_t>(i)].type == StructureType::Turret &&
                structures[static_cast<std::size_t>(i)].health > 0.0) {
                attack_order.push_back(AttackOrderItem{true, i, structures[static_cast<std::size_t>(i)].creation_order});
            }
        }
        for (int i = 0; i < static_cast<int>(mobiles.size()); ++i) {
            if (!mobiles[static_cast<std::size_t>(i)].breached && !mobiles[static_cast<std::size_t>(i)].self_destructed &&
                mobiles[static_cast<std::size_t>(i)].health > 0.0) {
                attack_order.push_back(AttackOrderItem{false, i, mobiles[static_cast<std::size_t>(i)].creation_order});
            }
        }
        std::sort(attack_order.begin(), attack_order.end(), [](const AttackOrderItem& a, const AttackOrderItem& b) {
            if (a.is_structure != b.is_structure) {
                return a.is_structure && !b.is_structure;
            }
            return a.creation_order < b.creation_order;
        });

        for (const AttackOrderItem& item : attack_order) {
            if (item.is_structure) {
                Structure& turret = structures[static_cast<std::size_t>(item.index)];
                if (turret.type != StructureType::Turret || turret.health <= 0.0) {
                    continue;
                }
                const PlayerId target_owner = turret.owner == PlayerId::P1 ? PlayerId::P2 : PlayerId::P1;
                const auto target = pick_turret_target(turret, target_owner, mobiles);
                if (!target.has_value()) {
                    continue;
                }
                Mobile& mobile = mobiles[static_cast<std::size_t>(target->index)];
                apply_damage(
                    mobile.health,
                    mobile.shield,
                    structure_stats(StructureType::Turret, turret.upgraded).attack_damage_walker
                );
            } else {
                Mobile& attacker = mobiles[static_cast<std::size_t>(item.index)];
                if (attacker.breached || attacker.self_destructed || attacker.health <= 0.0) {
                    continue;
                }
                const PlayerId target_owner = attacker.owner == PlayerId::P1 ? PlayerId::P2 : PlayerId::P1;
                if (const auto target_mobile = pick_mobile_mobile_target(attacker, target_owner, mobiles)) {
                    Mobile& mobile = mobiles[static_cast<std::size_t>(target_mobile->index)];
                    apply_damage(mobile.health, mobile.shield, mobile_stats(attacker.type).attack_damage_walker);
                    continue;
                }
                if (const auto target_structure = pick_mobile_structure_target(attacker, target_owner, structures)) {
                    Structure& structure = structures[static_cast<std::size_t>(target_structure->index)];
                    double dummy_shield = 0.0;
                    apply_damage(structure.health, dummy_shield, mobile_stats(attacker.type).attack_damage_tower);
                }
            }
        }
    }

    for (const Mobile& mobile : mobiles) {
        if (!mobile.breached && !mobile.self_destructed && mobile.health > 0.0) {
            if (mobile.owner == PlayerId::P1) {
                result.p1_remaining_mobiles += 1;
            } else {
                result.p2_remaining_mobiles += 1;
            }
        }
    }
    for (const Structure& structure : structures) {
        if (structure.health > 0.0) {
            result.remaining_structures += 1;
        }
    }
    result.structures = structures;
    return result;
}

std::string read_all(std::istream& input) {
    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

std::string read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("failed to open input file: " + path);
    }
    return read_all(file);
}

std::optional<std::string> extract_array_body(const std::string& json, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t key_pos = json.find(needle);
    if (key_pos == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t first_bracket = json.find('[', key_pos);
    if (first_bracket == std::string::npos) {
        return std::nullopt;
    }
    int depth = 0;
    for (std::size_t i = first_bracket; i < json.size(); ++i) {
        if (json[i] == '[') {
            ++depth;
        } else if (json[i] == ']') {
            --depth;
            if (depth == 0) {
                return json.substr(first_bracket + 1, i - first_bracket - 1);
            }
        }
    }
    return std::nullopt;
}

std::vector<std::string> split_object_texts(const std::string& body) {
    std::vector<std::string> objects;
    int depth = 0;
    std::size_t start = std::string::npos;
    for (std::size_t i = 0; i < body.size(); ++i) {
        if (body[i] == '{') {
            if (depth == 0) {
                start = i;
            }
            ++depth;
        } else if (body[i] == '}') {
            --depth;
            if (depth == 0 && start != std::string::npos) {
                objects.push_back(body.substr(start, i - start + 1));
                start = std::string::npos;
            }
        }
    }
    return objects;
}

std::optional<int> parse_optional_int(const std::string& text, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t key_pos = text.find(needle);
    if (key_pos == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t colon = text.find(':', key_pos);
    if (colon == std::string::npos) {
        return std::nullopt;
    }
    std::size_t start = colon + 1;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = start;
    if (end < text.size() && text[end] == '-') {
        ++end;
    }
    while (end < text.size() && std::isdigit(static_cast<unsigned char>(text[end]))) {
        ++end;
    }
    if (end == start) {
        return std::nullopt;
    }
    return std::stoi(text.substr(start, end - start));
}

std::optional<double> parse_optional_double(const std::string& text, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t key_pos = text.find(needle);
    if (key_pos == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t colon = text.find(':', key_pos);
    if (colon == std::string::npos) {
        return std::nullopt;
    }
    std::size_t start = colon + 1;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = start;
    if (end < text.size() && text[end] == '-') {
        ++end;
    }
    while (end < text.size() &&
           (std::isdigit(static_cast<unsigned char>(text[end])) || text[end] == '.')) {
        ++end;
    }
    if (end == start) {
        return std::nullopt;
    }
    return std::stod(text.substr(start, end - start));
}

std::optional<bool> parse_optional_bool(const std::string& text, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t key_pos = text.find(needle);
    if (key_pos == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t colon = text.find(':', key_pos);
    if (colon == std::string::npos) {
        return std::nullopt;
    }
    if (text.find("true", colon) != std::string::npos &&
        text.find("true", colon) < text.find_first_of(",}", colon)) {
        return true;
    }
    if (text.find("false", colon) != std::string::npos &&
        text.find("false", colon) < text.find_first_of(",}", colon)) {
        return false;
    }
    return std::nullopt;
}

std::optional<std::string> parse_optional_string(const std::string& text, const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t key_pos = text.find(needle);
    if (key_pos == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t colon = text.find(':', key_pos);
    if (colon == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t first_quote = text.find('"', colon + 1);
    if (first_quote == std::string::npos) {
        return std::nullopt;
    }
    const std::size_t second_quote = text.find('"', first_quote + 1);
    if (second_quote == std::string::npos) {
        return std::nullopt;
    }
    return text.substr(first_quote + 1, second_quote - first_quote - 1);
}

StructureType parse_structure_type(const std::string& value) {
    if (value == "wall") {
        return StructureType::Wall;
    }
    if (value == "support") {
        return StructureType::Support;
    }
    if (value == "turret") {
        return StructureType::Turret;
    }
    throw std::runtime_error("unknown structure type: " + value);
}

MobileType parse_mobile_type(const std::string& value) {
    if (value == "scout") {
        return MobileType::Scout;
    }
    if (value == "emp") {
        return MobileType::Emp;
    }
    if (value == "scrambler") {
        return MobileType::Scrambler;
    }
    throw std::runtime_error("unknown mobile type: " + value);
}

std::vector<Structure> parse_structures(const std::string& json, const std::string& key, PlayerId owner) {
    std::vector<Structure> result;
    const auto body = extract_array_body(json, key);
    if (!body.has_value()) {
        return result;
    }
    int creation_order = 0;
    for (const std::string& object_text : split_object_texts(*body)) {
        const auto type = parse_optional_string(object_text, "type");
        const auto x = parse_optional_int(object_text, "x");
        const auto y = parse_optional_int(object_text, "y");
        if (!type.has_value() || !x.has_value() || !y.has_value()) {
            continue;
        }
        const bool upgraded = parse_optional_bool(object_text, "upgraded").value_or(false);
        const StructureType structure_type = parse_structure_type(*type);
        const double default_health = structure_stats(structure_type, upgraded).health;
        const double health = parse_optional_double(object_text, "health").value_or(default_health);
        result.push_back(Structure{
            structure_type,
            owner,
            Position{*x, *y},
            upgraded,
            health,
            ++creation_order,
            {},
        });
    }
    return result;
}

std::vector<Deployment> parse_deployments(const std::string& json, const std::string& key) {
    std::vector<Deployment> result;
    const auto body = extract_array_body(json, key);
    if (!body.has_value()) {
        return result;
    }
    for (const std::string& object_text : split_object_texts(*body)) {
        const auto type = parse_optional_string(object_text, "type");
        const auto x = parse_optional_int(object_text, "x");
        const auto y = parse_optional_int(object_text, "y");
        const int count = parse_optional_int(object_text, "count").value_or(1);
        if (!type.has_value() || !x.has_value() || !y.has_value()) {
            continue;
        }
        result.push_back(Deployment{parse_mobile_type(*type), count, Position{*x, *y}});
    }
    return result;
}

std::vector<Deployment> parse_legacy_deployments(const std::string& json) {
    std::vector<Deployment> result;
    const auto body = extract_array_body(json, "spawn_points");
    if (!body.has_value()) {
        return result;
    }
    const int scout_count = parse_optional_int(json, "scout_count").value_or(5);
    std::size_t pos = 0;
    while (pos < body->size()) {
        const std::size_t open = body->find('[', pos);
        if (open == std::string::npos) {
            break;
        }
        const std::size_t comma = body->find(',', open);
        const std::size_t close = body->find(']', comma);
        if (comma == std::string::npos || close == std::string::npos) {
            break;
        }
        const int x = std::stoi(body->substr(open + 1, comma - open - 1));
        const int y = std::stoi(body->substr(comma + 1, close - comma - 1));
        result.push_back(Deployment{MobileType::Scout, scout_count, Position{x, y}});
        pos = close + 1;
    }
    return result;
}

ScenarioInput parse_json_input(const std::string& json) {
    ScenarioInput input;
    input.p1_health = parse_optional_double(json, "p1_health").value_or(kInitialPlayerHealth);
    input.p2_health = parse_optional_double(json, "p2_health").value_or(kInitialPlayerHealth);
    input.p1_structures = parse_structures(json, "p1_structures", PlayerId::P1);
    input.p2_structures = parse_structures(json, "p2_structures", PlayerId::P2);
    input.p1_deployments = parse_deployments(json, "p1_deployments");
    input.p2_deployments = parse_deployments(json, "p2_deployments");

    if (input.p2_structures.empty()) {
        const auto legacy_turrets = extract_array_body(json, "enemy_turrets");
        if (legacy_turrets.has_value()) {
            input.p2_structures = parse_structures(
                "{\"p2_structures\":[" + *legacy_turrets + "]}",
                "p2_structures",
                PlayerId::P2
            );
            for (Structure& structure : input.p2_structures) {
                if (structure.type == StructureType::Wall) {
                    structure.type = StructureType::Turret;
                    structure.health = structure_stats(StructureType::Turret, structure.upgraded).health;
                }
            }
        }
    }
    if (input.p1_deployments.empty()) {
        input.p1_deployments = parse_legacy_deployments(json);
    }
    return input;
}

void print_result(const SimulationResult& result) {
    std::cout
        << "{\n"
        << "  \"p1_health\": " << result.p1_health << ",\n"
        << "  \"p2_health\": " << result.p2_health << ",\n"
        << "  \"p1_breaches\": " << result.p1_breaches << ",\n"
        << "  \"p2_breaches\": " << result.p2_breaches << ",\n"
        << "  \"p1_remaining_mobiles\": " << result.p1_remaining_mobiles << ",\n"
        << "  \"p2_remaining_mobiles\": " << result.p2_remaining_mobiles << ",\n"
        << "  \"remaining_structures\": " << result.remaining_structures << ",\n"
        << "  \"frames\": " << result.frames << ",\n"
        << "  \"structures\": [\n";

    for (std::size_t i = 0; i < result.structures.size(); ++i) {
        const Structure& structure = result.structures[i];
        const char* owner = structure.owner == PlayerId::P1 ? "p1" : "p2";
        const char* type = structure.type == StructureType::Wall
            ? "wall"
            : (structure.type == StructureType::Support ? "support" : "turret");
        std::cout
            << "    {\"owner\": \"" << owner
            << "\", \"type\": \"" << type
            << "\", \"x\": " << structure.pos.x
            << ", \"y\": " << structure.pos.y
            << ", \"upgraded\": " << (structure.upgraded ? "true" : "false")
            << ", \"health\": " << structure.health
            << "}";
        if (i + 1 != result.structures.size()) {
            std::cout << ",";
        }
        std::cout << "\n";
    }

    std::cout << "  ]\n}\n";
}

ScenarioInput default_input() {
    return ScenarioInput{
        kInitialPlayerHealth,
        kInitialPlayerHealth,
        {},
        {
            Structure{
                StructureType::Turret, PlayerId::P2, Position{25, 15}, true,
                structure_stats(StructureType::Turret, true).health, 1, {}
            },
            Structure{
                StructureType::Turret, PlayerId::P2, Position{25, 14}, true,
                structure_stats(StructureType::Turret, true).health, 2, {}
            },
            Structure{
                StructureType::Turret, PlayerId::P2, Position{24, 14}, true,
                structure_stats(StructureType::Turret, true).health, 3, {}
            },
        },
        {Deployment{MobileType::Scout, 5, Position{14, 0}}},
        {}
    };
}

}  // namespace

int main(int argc, char** argv) {
    try {
        ScenarioInput input = default_input();
        if (argc >= 2) {
            std::string payload;
            const std::string arg1 = argv[1];
            if (arg1 == "--json" && argc >= 3) {
                payload = argv[2] == std::string("-") ? read_all(std::cin) : read_file(argv[2]);
            } else {
                payload = read_file(arg1);
            }
            input = parse_json_input(payload);
        }

        print_result(simulate(input));
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        std::cerr << "usage: java2cpp_engine_cli [scenario.json | --json scenario.json | --json -]\n";
        return 1;
    }
}
