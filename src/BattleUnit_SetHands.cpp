#include "game/actor_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
int BattleUnit_SetHands(BattleUnit *battleUnit, int arg1, int arg2, int arg3)
{
    int *unit = (int *)battleUnit;
    int new_var;
    new_var = arg1;
    if (((arg2 | new_var) >= 0) && (BattleUnit_CheckCond((BattleUnit *)unit, arg3) != 0)) {
        Actor_SetHands((Actor *)*unit, arg1, arg2, 0);
    }
    return 0;
}
}
