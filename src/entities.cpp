#include "steppeguard/entities.hpp"

#include <algorithm>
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
    if (!(amount > 0.0f) || !std::isfinite(amount)) {
        return;
    }

    std::visit(
        Overloaded{
            [amount](CommandPost& e) noexcept {
                const int dmg = static_cast<int>(std::lround(amount));
                e.hp = std::max(0, e.hp - dmg);
            },
            [amount](Turret& e) noexcept {
                const int dmg = static_cast<int>(std::lround(amount));
                e.cooldown_sec = std::max(0.0f, e.cooldown_sec - static_cast<float>(dmg) * 0.0f);
                (void)e;
            },
            [amount](EnemyUnit& e) noexcept {
                e.hp = std::max(0.0f, e.hp - amount);
            },
            [amount](Barricade& e) noexcept {
                e.durability = std::max(0.0f, e.durability - amount);
            },
        },
        entity);
}

} // namespace steppeguard