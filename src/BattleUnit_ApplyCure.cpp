#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

extern "C" {
unsigned int BattleUnit_ApplyCure(BattleUnit *unit, unsigned int param_2, unsigned int mode)
{
    unsigned int uVar1;
    int iVar2;

    iVar2 = 0;
    uVar1 = 0;
    switch (param_2) {
    case 6:
        iVar2 = BattleUnit_CureAilments((BattleUnitView *)unit, 0);
        break;
    case 7:
    case 8:
        iVar2 = BattleUnit_CureAilments((BattleUnitView *)unit, 1);
        break;
    case 9:
    case 0x27:
        uVar1 = BattleUnit_RemoveBuffs((BattleUnitView *)unit, mode);
        break;
    case 10:
        iVar2 = BattleUnit_CureAilments((BattleUnitView *)unit, 2);
    }
    if (iVar2 != 0) {
        unit->hitFlags = unit->hitFlags | 0x2000;
    }
    return uVar1;
}
}
