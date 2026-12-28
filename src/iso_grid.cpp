#include "steppeguard/iso_grid.hpp"

#include <cmath>

namespace steppeguard {

IsoGrid::IsoGrid(IsoMetrics metrics)
    : metrics_(metrics)
    , cells_(static_cast<std::size_t>(metrics.width) * static_cast<std::size_t>(metrics.height),
             TerrainKind::Steppe) {}

bool IsoGrid::in_bounds(GridPos pos) const noexcept {
    return pos.x >= 0 && pos.y >= 0 && pos.x < metrics_.width && pos.y < metrics_.height;
}

std::size_t IsoGrid::index(GridPos pos) const noexcept {
    return static_cast<std::size_t>(pos.y) * static_cast<std::size_t>(metrics_.width) +
           static_cast<std::size_t>(pos.x);
}

std::optional<TerrainKind> IsoGrid::terrain_at(GridPos pos) const noexcept {
    if (!in_bounds(pos)) {
        return std::nullopt;
    }
    return cells_[index(pos)];
}

bool IsoGrid::set_terrain(GridPos pos, TerrainKind kind) noexcept {
    if (!in_bounds(pos)) {
        return false;
    }
    cells_[index(pos)] = kind;
    return true;
}

Vec2f IsoGrid::grid_to_screen(GridPos pos) const noexcept {
    const float half_w = metrics_.tile_width * 0.5f;
    const float half_h = metrics_.tile_height * 0.5f;

    const float fx = static_cast<float>(pos.x);
    const float fy = static_cast<float>(pos.y);

    return Vec2f{
        metrics_.origin.x + (fx - fy) * half_w,
        metrics_.origin.y + (fx + fy) * half_h,
    };
}

std::optional<GridPos> IsoGrid::screen_to_grid(Vec2f screen) const noexcept {
    if (!(metrics_.tile_width > 0.0f) || !(metrics_.tile_height > 0.0f)) {
        return std::nullopt;
    }

    const float half_w = metrics_.tile_width * 0.5f;
    const float half_h = metrics_.tile_height * 0.5f;

    const float dx = screen.x - metrics_.origin.x;
    const float dy = screen.y - metrics_.origin.y;

    const float sum = dy / half_h;   // x + y
    const float diff = dx / half_w;  // x - y

    const GridPos candidate{
        static_cast<int>(std::floor((sum + diff) * 0.5f)),
        static_cast<int>(std::floor((sum - diff) * 0.5f)),
    };

    if (!in_bounds(candidate)) {
        return std::nullopt;
    }
    return candidate;
}

std::vector<GridPos> IsoGrid::draw_order() const {
    std::vector<GridPos> order;
    order.reserve(cells_.size());

    // Для прямокутної сітки діагоналі d = x + y дають готовий depth-sort без std::sort
    const int max_diag = (metrics_.width - 1) + (metrics_.height - 1);
    for (int d = 0; d <= max_diag; ++d) {
        for (int x = 0; x < metrics_.width; ++x) {
            const int y = d - x;
            if (y >= 0 && y < metrics_.height) {
                order.push_back(GridPos{x, y});
            }
        }
    }
    return order;
}

} // namespace steppeguard