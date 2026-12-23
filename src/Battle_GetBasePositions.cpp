#include "game/battle_movement.h"

static inline int Kind(const BattleUnit *unit) { return unit->kind; }

static inline void ClearPosition(UnitPosition &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
}

extern "C" void Battle_GetBasePositions(Battle *battle, int mode, UnitPosition *left, UnitPosition *right)
{
    UnitPosition zero;
    ClearPosition(zero);
    *left = zero;
    ClearPosition(zero);
    *right = zero;
    BattleUnit **units = battle->units;
    switch (mode) {
    case 0:
        left->x = -1.0f;
        right->x = 1.0f;
        break;
    case 3:
        left->x = -1.5f;
        right->x = 1.5f;
        break;
    case 1:
        left->x = -2.0f;
        right->x = 2.0f;
        break;
    default:
        left->x = -4.0f;
        right->x = 4.0f;
        break;
    }
    if (units[0] && units[0]->kind == 0x72)
        left->x -= 1.1f;
    if (units[1]) {
        if (Kind(units[1]) == 0x70 ||
            Kind(units[1]) == 0x71 ||
            Kind(units[1]) == 0x72 ||
            Kind(units[1]) == 0x73 ||
            Kind(units[1]) == 0x74)
            right->x += 1.1f;
        if (Kind(units[1]) == 0x89 ||
            Kind(units[1]) == 0x8A ||
            Kind(units[1]) == 0x8B ||
            Kind(units[1]) == 0x8C ||
            Kind(units[1]) == 0x8D)
            right->x += 1.0f;
    }
}
