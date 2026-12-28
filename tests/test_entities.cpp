#include "steppeguard/entities.hpp"

#include <cassert>
#include <cmath>

int main() {
    using namespace steppeguard;

    Entity e = Turret{GridPos{2, 3}, TowerKind::MachineGun, 1, 0.0f};
    assert(entity_pos(e).x == 2);
    assert(entity_pos(e).y == 3);
    assert(entity_label(e) == "TURRET");
    assert(!is_hostile(e));

    Entity enemy = EnemyUnit{GridPos{0, 0}, EnemyKind::Drone, 25.0f, 1.5f, 1};
    assert(is_hostile(enemy));
    apply_damage(enemy, 100.0f);
    assert(std::get<EnemyUnit>(enemy).hp == 0.0f);

    return 0;
}