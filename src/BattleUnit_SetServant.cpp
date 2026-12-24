#include "game/battle_unit.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {
void BattleUnit_SetServant(BattleUnit *unit, int param_2)
{
    int iVar1;
    int new_var;
    unsigned int uVar2;
    iVar1 = (int)Battle_Get();
    if (iVar1 != 0) {
        if ((param_2 < 0) || ((3 + 1) <= param_2)) {
            uVar2 = 0;
        } else {
            new_var = iVar1 + 0xf4;
            uVar2 = *((unsigned int *)(new_var + (param_2 * 4)));
        }
        unit->servant = (BattleUnit *)uVar2;
    }
    return;
}
}
