#pragma once

#include <cstddef>
#include <optional>
#include <vector>

namespace steppeguard
{

    struct GridPos
    {
        int x{};
        int y{};

        friend constexpr bool operator==(const GridPos &, const GridPos &) = default;
    };

    struct Vec2f
    {
        float x{};
        float y{};
    };

    enum class TerrainKind
    {
        Steppe,
        Road,
        Water,
        Hill,
        Blocked,
    };

    struct IsoMetrics
    {
        int width{};
        int height{};
        float tile_width{};
        float tile_height{};
        Vec2f origin{};
    };

    class IsoGrid
    {
    public:
        explicit IsoGrid(IsoMetrics metrics);

        [[nodiscard]] const IsoMetrics &metrics() const noexcept { return metrics_; }

        [[nodiscard]] bool in_bounds(GridPos pos) const noexcept;
        [[nodiscard]] std::optional<TerrainKind> terrain_at(GridPos pos) const noexcept;
        bool set_terrain(GridPos pos, TerrainKind kind) noexcept;

        [[nodiscard]] Vec2f grid_to_screen(GridPos pos) const noexcept;
        [[nodiscard]] std::optional<GridPos> screen_to_grid(Vec2f screen) const noexcept;
        [[nodiscard]] std::vector<GridPos> draw_order() const;

    private:
        [[nodiscard]] std::size_t index(GridPos pos) const noexcept;

        IsoMetrics metrics_{};
        std::vector<TerrainKind> cells_{};
    };

} // namespace steppeguard