#include "steppeguard/wave_parser.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <string_view>

namespace steppeguard {

namespace {

constexpr std::string_view kWhitespace = " \t\r";

[[nodiscard]] std::string_view trim_ascii(std::string_view sv) noexcept {
    const auto first = sv.find_first_not_of(kWhitespace);
    if (first == std::string_view::npos) {
        return {};
    }
    const auto last = sv.find_last_not_of(kWhitespace);
    return sv.substr(first, last - first + 1);
}

[[nodiscard]] std::string_view strip_comment(std::string_view line) noexcept {
    const auto hash = line.find('#');
    if (hash == std::string_view::npos) {
        return line;
    }
    return line.substr(0, hash);
}

[[nodiscard]] std::string_view next_token(std::string_view& rest) noexcept {
    rest = trim_ascii(rest);
    if (rest.empty()) {
        return {};
    }
    const auto sep = rest.find_first_of(kWhitespace);
    if (sep == std::string_view::npos) {
        const auto tok = rest;
        rest = {};
        return tok;
    }
    const auto tok = rest.substr(0, sep);
    rest.remove_prefix(sep);
    return tok;
}

template <typename Int>
[[nodiscard]] bool parse_int_token(std::string_view tok, Int& out) noexcept {
    if (tok.empty()) {
        return false;
    }
    const auto* begin = tok.data();
    const auto* end = begin + tok.size();
    const auto [ptr, ec] = std::from_chars(begin, end, out);
    return ec == std::errc{} && ptr == end;
}

[[nodiscard]] bool parse_float_token(std::string_view tok, float& out) noexcept {
    if (tok.empty()) {
        return false;
    }
    const auto* begin = tok.data();
    const auto* end = begin + tok.size();
    const auto [ptr, ec] = std::from_chars(begin, end, out);
    return ec == std::errc{} && ptr == end && std::isfinite(out);
}

} // namespace

std::optional<EnemyKind> parse_enemy_kind(std::string_view sv) noexcept {
    if (sv == "INFANTRY") {
        return EnemyKind::Infantry;
    }
    if (sv == "DRONE") {
        return EnemyKind::Drone;
    }
    if (sv == "ARMOR") {
        return EnemyKind::Armor;
    }
    if (sv == "EW") {
        return EnemyKind::Ew;
    }
    return std::nullopt;
}

std::optional<WaveSpawn> parse_wave_line(std::string_view line) noexcept {
    const auto clean = trim_ascii(strip_comment(line));
    if (clean.empty()) {
        return std::nullopt;
    }

    std::string_view rest = clean;
    const auto kind_tok = next_token(rest);
    const auto count_tok = next_token(rest);
    const auto interval_tok = next_token(rest);
    const auto route_tok = next_token(rest);
    const auto extra_tok = next_token(rest);

    if (!extra_tok.empty()) {
        return std::nullopt;
    }

    const auto kind = parse_enemy_kind(kind_tok);
    if (!kind.has_value()) {
        return std::nullopt;
    }

    int count = 0;
    if (!parse_int_token(count_tok, count) || count <= 0) {
        return std::nullopt;
    }

    float interval = 0.0f;
    if (!parse_float_token(interval_tok, interval) || !(interval > 0.0f)) {
        return std::nullopt;
    }

    int route_id = 0;
    if (!parse_int_token(route_tok, route_id) || route_id < 0) {
        return std::nullopt;
    }

    return WaveSpawn{*kind, count, interval, route_id};
}

std::vector<WaveSpawn> parse_wave(std::string_view text) {
    std::vector<WaveSpawn> result;
    if (text.empty()) {
        return result;
    }

    const auto approx_lines = static_cast<std::size_t>(std::count(text.begin(), text.end(), '\n')) + 1;
    result.reserve(approx_lines);

    std::size_t pos = 0;
    while (pos < text.size()) {
        const auto nl = text.find('\n', pos);
        if (nl == std::string_view::npos) {
            if (auto spawn = parse_wave_line(text.substr(pos))) {
                result.push_back(*spawn);
            }
            break;
        }

        if (auto spawn = parse_wave_line(text.substr(pos, nl - pos))) {
            result.push_back(*spawn);
        }
        pos = nl + 1;
    }

    return result;
}

} // namespace steppeguard