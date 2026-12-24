#include "game/actor_funcs.h"
struct BattleUnit;

extern "C" {
int BattleUnit_CheckCond(int *, int);

int BattleUnit_ShowWeapon(BattleUnit *battleUnit, int arg1, int arg2, int arg3)
{
    int *unit = (int *)battleUnit;
    int new_var;
    new_var = arg1;
    if (((arg2 | new_var) >= 0) && (BattleUnit_CheckCond(unit, arg3) != 0)) {
        Actor_ShowWeapon((Actor *)*unit, arg1, arg2);
    }
    return 0;
}
}
