extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"

typedef struct UnitState {
    char pad[0x50];
    int state;
} UnitState;

int Battle_IsUnitUp(Battle *battle, int index, int arg2)
{
    int result = 1;
    UnitState *unit = (UnitState *)Battle_UnitAt(battle->units, index);
    if (unit->state == 6)
        result = 0;
    return result;
}
}
