#pragma once

#include "steppeguard/iso_grid.hpp"
#include "steppeguard/wave_parser.hpp"

#include <cstdint>
#include <string_view>
#include <variant>

namespace steppeguard
{
    enum class TowerKind : std::uint8_t
    {
        MachineGun,
        AntiDrone,
        Artillery,
        EwJammer
    };

    struct CommandPost
    {
        GridPos pos{};
        int hp{100};
    };

    struct Turret
    {
        GridPos pos{};
        TowerKind kind{TowerKind::MachineGun};
        int level{1};
        float cooldown_sec{0.0f};
        float hp{100.0f};
    };

    struct EnemyUnit
    {
        GridPos pos{};
        EnemyKind kind{EnemyKind::Infantry};
        float hp{100.0f};
        float speed_cells_per_sec{1.0f};
        int route_id{0};
    };

    struct Barricade
    {
        GridPos pos{};
        float durability{50.0f};
    };

    using Entity = std::variant<CommandPost, Turret, EnemyUnit, Barricade>;

    template <class... Ts>
    struct Overloaded : Ts...
    {
        using Ts::operator()...;
    };

    template <class... Ts>
    Overloaded(Ts...) -> Overloaded<Ts...>;
    [[nodiscard]] GridPos entity_pos(const Entity &entity) noexcept;
    [[nodiscard]] std::string_view entity_label(const Entity &entity) noexcept;
    [[nodiscard]] bool is_hostile(const Entity &entity) noexcept;
    void apply_damage(Entity &entity, float amount) noexcept;
}