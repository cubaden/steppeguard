#include "steppeguard/iso_grid.hpp"
#include "steppeguard/routes.hpp"
#include "steppeguard/wave_parser.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

bool approx_eq(float a, float b, float eps = 1e-3f) noexcept {
    return std::fabs(a - b) <= eps;
}

void require(bool cond, const char* msg) {
    if (!cond) {
        std::cerr << "FAIL: " << msg << '\n';
        std::abort();
    }
}

void test_route_follower_edge_cases(const steppeguard::IsoGrid& grid) {
    using namespace steppeguard;

    RouteTable routes;
    const std::vector<GridPos> with_zero_segment{
        GridPos{0, 0},
        GridPos{3, 0},
        GridPos{3, 0}, // нульовий сегмент
        GridPos{3, 2},
    };
    require(routes.add_route(10, with_zero_segment, grid), "add_route(10) failed");

    const Route* route_zero = routes.find(10);
    require(route_zero != nullptr, "route_zero is nullptr");

    RouteFollower follower;

    // dt <= 0 або speed <= 0 не повинні змінювати стан
    follower.advance(*route_zero, 1.0f, 0.0f);
    require(!follower.reached_goal && follower.segment_index == 0 && approx_eq(follower.segment_progress, 0.0f),
            "dt == 0 should not advance");

    follower.advance(*route_zero, 1.0f, -0.5f);
    require(!follower.reached_goal && follower.segment_index == 0 && approx_eq(follower.segment_progress, 0.0f),
            "negative dt should not advance");

    follower.advance(*route_zero, 0.0f, 1.0f);
    require(!follower.reached_goal && follower.segment_index == 0 && approx_eq(follower.segment_progress, 0.0f),
            "zero speed should not advance");

    // Проходимо перший сегмент (3.0 клітинки) і перескакуємо нульовий сегмент одразу на (3,0) -> (3,2)
    follower.advance(*route_zero, 1.0f, 3.5f);
    require(!follower.reached_goal, "should still be moving after 3.5 cells");
    require(follower.segment_index == 2, "zero-length segment should be skipped");
    require(approx_eq(follower.segment_progress, 0.25f), "remaining 0.5 of 2.0 should give 0.25 progress");
    require(follower.current_cell(*route_zero) == GridPos{3, 0}, "cell should be (3,0)");

    // Доходимо до кінця маршруту
    follower.advance(*route_zero, 1.0f, 2.0f);
    require(follower.reached_goal, "should reach goal");
    require(follower.current_cell(*route_zero) == GridPos{3, 2}, "final cell should be (3,2)");

    // Маршрут лише з нульових сегментів має коректно завершитися
    const std::vector<GridPos> degenerate{GridPos{1, 1}, GridPos{1, 1}};
    require(routes.add_route(11, degenerate, grid), "add_route(11) failed");
    const Route* route_deg = routes.find(11);
    require(route_deg != nullptr, "route_deg is nullptr");

    RouteFollower deg_follower;
    deg_follower.advance(*route_deg, 1.0f, 0.1f);
    require(deg_follower.reached_goal, "degenerate route should reach goal");
    require(deg_follower.current_cell(*route_deg) == GridPos{1, 1}, "degenerate cell mismatch");
}

} // namespace

int main() {
    using namespace steppeguard;

    const IsoGrid grid{IsoMetrics{6, 5, 64.0f, 32.0f, Vec2f{320.0f, 64.0f}}};

    RouteTable routes;
    const std::vector<GridPos> waypoints{
        GridPos{0, 0},
        GridPos{3, 0},
        GridPos{3, 2},
    };

    require(routes.add_route(0, waypoints, grid), "add_route(0) failed");

    const Route* route0 = routes.find(0);
    require(route0 != nullptr && route0->waypoints.size() == 3, "invalid route0");
    require(routes.find(999) == nullptr, "find(999) should be nullptr");

    constexpr std::string_view wave_text =
        "# Test wave\n"
        "INFANTRY 3 1.0 0\n"
        "DRONE 1 0.5 42\n";

    const auto spawns = parse_wave(wave_text);
    require(spawns.size() == 2, "parse_wave failed");

    const auto errors = validate_wave_routes(spawns, routes);
    require(errors.size() == 1 && errors[0].route_id == 42, "validate_wave_routes failed");

    RouteFollower follower;
    require(follower.current_cell(*route0) == GridPos{0, 0}, "initial current_cell mismatch");

    test_route_follower_edge_cases(grid);

    // Крок 1: 1.5 клітинки вздовж сегмента (0,0) -> (3,0)
    follower.advance(*route0, 1.0f, 1.5f);
    require(!follower.reached_goal, "step 1 should not reach goal");
    require(follower.segment_index == 0, "step 1 segment_index mismatch");
    require(approx_eq(follower.segment_progress, 0.5f), "step 1 segment_progress mismatch");
    require(follower.current_cell(*route0) == GridPos{0, 0}, "step 1 current_cell mismatch");

    const Vec2f mid_screen = follower.screen_position(*route0, grid);
    const Vec2f p0 = grid.grid_to_screen(GridPos{0, 0});
    const Vec2f p1 = grid.grid_to_screen(GridPos{3, 0});
    require(approx_eq(mid_screen.x, p0.x + (p1.x - p0.x) * 0.5f), "mid_screen.x mismatch");
    require(approx_eq(mid_screen.y, p0.y + (p1.y - p0.y) * 0.5f), "mid_screen.y mismatch");

    // Крок 2: доходимо до кінця маршруту (3,2)
    follower.advance(*route0, 2.0f, 2.5f);
    require(follower.reached_goal, "step 2 should reach goal");
    require(follower.current_cell(*route0) == GridPos{3, 2}, "step 2 current_cell mismatch");

    // Повторний виклик після досягнення цілі не повинен ламати стан
    follower.advance(*route0, 1.0f, 1.0f);
    require(follower.reached_goal, "repeat advance should keep reached_goal");
    require(follower.current_cell(*route0) == GridPos{3, 2}, "repeat advance cell mismatch");

    return 0;
}