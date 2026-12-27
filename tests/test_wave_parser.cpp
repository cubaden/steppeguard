#include "steppeguard/wave_parser.hpp"
#include <cassert>
#include <cmath>
#include <string_view>
int main() {
    using namespace steppeguard;
    const auto k = parse_enemy_kind("DRONE");
    assert(k.has_value() && *k == EnemyKind::Drone);
    const auto s = parse_wave_line("  ARMOR 3 2.5 1   # heavy\r");
    assert(s.has_value() && s->count == 3 && std::fabs(s->interval_sec - 2.5f) < 1e-5f);
    const auto w = parse_wave("# h\nINFANTRY 4 0.5 0\nBAD\nEW 1 2.0 2\n");
    assert(w.size() == 2);
    return 0;
}