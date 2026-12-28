#include "steppeguard/routes.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace steppeguard {

bool RouteTable::add_route(int route_id, std::vector<GridPos> waypoints, const IsoGrid& grid) {
    if (route_id < 0 || waypoints.empty()) {
        return false;
    }

    for (const GridPos& cell : waypoints) {
        if (!grid.in_bounds(cell)) {
            return false;
        }
    }

    Route route{route_id, std::move(waypoints)};
    routes_[route_id] = std::move(route);
    return true;
}

const Route* RouteTable::find(int route_id) const noexcept {
    const auto it = routes_.find(route_id);
    if (it == routes_.end()) {
        return nullptr;
    }
    return &it->second;
}

GridPos RouteFollower::current_cell(const Route& route) const noexcept {
    if (route.waypoints.empty()) {
        return {};
    }
    if (reached_goal || segment_index >= route.waypoints.size()) {
        return route.waypoints.back();
    }
    return route.waypoints[segment_index];
}

Vec2f RouteFollower::screen_position(const Route& route, const IsoGrid& grid) const noexcept {
    if (route.waypoints.empty()) {
        return grid.metrics().origin;
    }
    if (reached_goal || segment_index + 1 >= route.waypoints.size()) {
        return grid.grid_to_screen(route.waypoints.back());
    }

    const Vec2f a = grid.grid_to_screen(route.waypoints[segment_index]);
    const Vec2f b = grid.grid_to_screen(route.waypoints[segment_index + 1]);
    const float t = std::clamp(segment_progress, 0.0f, 1.0f);

    return Vec2f{
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
    };
}

void RouteFollower::advance(const Route& route, float speed_cells_per_sec, float dt_sec) noexcept {
    if (reached_goal || route.waypoints.size() < 2) {
        if (route.waypoints.size() == 1) {
            reached_goal = true;
        }
        return;
    }

    if (!(dt_sec > 0.0f) || !(speed_cells_per_sec > 0.0f)) {
        return;
    }

    constexpr float kZeroSegmentEps = 1e-4f;
    float remaining = speed_cells_per_sec * dt_sec;
    const std::size_t segment_count = route.waypoints.size() - 1;

    while (remaining > 0.0f && segment_index < segment_count) {
        const GridPos a = route.waypoints[segment_index];
        const GridPos b = route.waypoints[segment_index + 1];
        const float dx = static_cast<float>(b.x - a.x);
        const float dy = static_cast<float>(b.y - a.y);
        const float seg_len = std::hypot(dx, dy);

        // Нульовий сегмент: миттєво переходимо до наступного без витрат дистанції
        if (seg_len <= kZeroSegmentEps) {
            ++segment_index;
            segment_progress = 0.0f;
            continue;
        }

        const float dist_left_in_seg = seg_len * (1.0f - segment_progress);
        if (remaining < dist_left_in_seg) {
            segment_progress += remaining / seg_len;
            remaining = 0.0f;
        } else {
            remaining -= dist_left_in_seg;
            ++segment_index;
            segment_progress = 0.0f;
        }
    }

    if (segment_index >= segment_count) {
        segment_index = segment_count - 1;
        segment_progress = 1.0f;
        reached_goal = true;
    }
}

std::vector<WaveValidationError> validate_wave_routes(
    const std::vector<WaveSpawn>& spawns,
    const RouteTable& routes) {
    std::vector<WaveValidationError> errors;

    for (std::size_t i = 0; i < spawns.size(); ++i) {
        const int route_id = spawns[i].route_id;
        const Route* route = routes.find(route_id);
        if (route == nullptr || route->empty()) {
            errors.push_back(WaveValidationError{i, route_id});
        }
    }

    return errors;
}

} // namespace steppeguard