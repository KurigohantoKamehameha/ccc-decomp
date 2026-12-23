extern "C" {

#include "game/battle.h"

typedef struct UnitState {
    char pad[0x50];
    int f50;
} UnitState;

int Battle_IsUnitUp(Battle *battle, int index)
{
    int result = 1;
    UnitState *unit = (UnitState *)Battle_UnitAt(battle->units, index);
    if (unit->f50 == 6) result = 0;
    return result;
}

}
