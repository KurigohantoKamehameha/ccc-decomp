#include "game/battle_unit.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
void BattleUnit_SetFoe(BattleUnit *unit, int param_2)
{
    int iVar1;
    unsigned int uVar2;
    unsigned char new_var;
    iVar1 = (int)Battle_Get();
    if (iVar1 != 0) {
        if ((param_2 < 0) || (param_2 > 3)) {
            uVar2 = 0;
        } else {
            new_var = 0xf4;
            uVar2 = *((unsigned int *)((iVar1 + new_var) + (param_2 * 4)));
        }
        unit->foe = (BattleUnit *)uVar2;
    }
    return;
}
}
