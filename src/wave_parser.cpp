#include "steppeguard/wave_parser.hpp"
#include <charconv>
#include <cmath>
#include <string_view>
namespace steppeguard {
namespace {
constexpr std::string_view kWs = " \t\r";
[[nodiscard]] std::string_view trim_ascii(std::string_view sv) noexcept {
    const auto f = sv.find_first_not_of(kWs);
    if (f == std::string_view::npos) return {};
    const auto l = sv.find_last_not_of(kWs);
    return sv.substr(f, l - f + 1);
}
[[nodiscard]] std::string_view strip_comment(std::string_view line) noexcept {
    const auto h = line.find('#');
    return h == std::string_view::npos ? line : line.substr(0, h);
}
[[nodiscard]] std::string_view next_token(std::string_view& rest) noexcept {
    rest = trim_ascii(rest);
    if (rest.empty()) return {};
    const auto s = rest.find_first_of(kWs);
    if (s == std::string_view::npos) { const auto t = rest; rest = {}; return t; }
    const auto t = rest.substr(0, s); rest.remove_prefix(s); return t;
}
template <typename Int>
[[nodiscard]] bool parse_int_token(std::string_view tok, Int& out) noexcept {
    if (tok.empty()) return false;
    const auto* b = tok.data(); const auto* e = b + tok.size();
    const auto [p, ec] = std::from_chars(b, e, out);
    return ec == std::errc{} && p == e;
}
[[nodiscard]] bool parse_float_token(std::string_view tok, float& out) noexcept {
    if (tok.empty()) return false;
    const auto* b = tok.data(); const auto* e = b + tok.size();
    const auto [p, ec] = std::from_chars(b, e, out);
    return ec == std::errc{} && p == e && std::isfinite(out);
}
}
std::optional<EnemyKind> parse_enemy_kind(std::string_view sv) noexcept { return std::nullopt; }
std::optional<WaveSpawn> parse_wave_line(std::string_view line) noexcept { return std::nullopt; }
std::vector<WaveSpawn> parse_wave(std::string_view text) { return {}; }
}