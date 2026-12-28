#include "steppeguard/entities.hpp"

#include <algorithm>
#include <type_traits>
#include <cmath>

namespace steppeguard {

GridPos entity_pos(const Entity& entity) noexcept {
    return std::visit(
        Overloaded{
            [](const CommandPost& e) noexcept { return e.pos; },
            [](const Turret& e) noexcept { return e.pos; },
            [](const EnemyUnit& e) noexcept { return e.pos; },
            [](const Barricade& e) noexcept { return e.pos; },
        },
        entity);
}

std::string_view entity_label(const Entity& entity) noexcept {
    return std::visit(
        Overloaded{
            [](const CommandPost&) noexcept -> std::string_view { return "HQ"; },
            [](const Turret&) noexcept -> std::string_view { return "TURRET"; },
            [](const EnemyUnit&) noexcept -> std::string_view { return "ENEMY"; },
            [](const Barricade&) noexcept -> std::string_view { return "BARRICADE"; },
        },
        entity);
}

bool is_hostile(const Entity& entity) noexcept {
    return std::visit(
        Overloaded{
            [](const EnemyUnit&) noexcept { return true; },
            [](const auto&) noexcept { return false; },
        },
        entity);
}

void apply_damage(Entity& entity, float amount) noexcept {
    if (!(amount > 0.0f)) {
        return;
    }

    std::visit(
        [amount](auto& e) noexcept {
            using T = std::decay_t<decltype(e)>;
            if constexpr (std::is_same_v<T, Turret> || std::is_same_v<T, EnemyUnit>) {
                e.hp = std::max(0.0f, e.hp - amount);
            } else if constexpr (std::is_same_v<T, CommandPost>) {
                const int dmg = static_cast<int>(amount);
                e.hp = std::max(0, e.hp - dmg);
            } else if constexpr (std::is_same_v<T, Barricade>) {
                // Замініть на реальне поле Barricade (наприклад, e.durability), якщо воно є
                (void)e;
            }
        },
        entity);
}

} // namespace steppeguard