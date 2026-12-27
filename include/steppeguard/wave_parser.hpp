#pragma once
#include <optional>
#include <string_view>
#include <vector>
namespace steppeguard {
enum class EnemyKind { Infantry, Drone, Armor, Ew };
struct WaveSpawn { EnemyKind kind{EnemyKind::Infantry}; int count{0}; float interval_sec{1.0f}; int route_id{0}; };
[[nodiscard]] std::optional<EnemyKind> parse_enemy_kind(std::string_view sv) noexcept;
[[nodiscard]] std::optional<WaveSpawn> parse_wave_line(std::string_view line) noexcept;
[[nodiscard]] std::vector<WaveSpawn> parse_wave(std::string_view text);
}