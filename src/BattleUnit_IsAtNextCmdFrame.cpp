#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

extern "C" {
unsigned int BattleUnit_IsAtNextCmdFrame(BattleUnit *unit)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = 0;
    iVar2 = 0;
    switch (unit->state) {
    case 9:
        iVar2 = *(int *)(unit->actionTimes + 0x2c);
        break;
    case 10:
        iVar2 = *(int *)(unit->actionTimes + 0x30);
        break;
    case 0xc:
        iVar2 = *(int *)(unit->actionTimes + 0x38);
        break;
    case 0xd:
        iVar2 = *(int *)(unit->actionTimes + 0x3c);
        break;
    case 0xf:
        iVar2 = *(int *)(unit->actionTimes + 0x44);
        break;
    case 0x10:
        iVar2 = *(int *)(unit->actionTimes + 0x48);
    }
    iVar2--;
    if ((iVar2 > 0) && (iVar2 == unit->frame)) {
        uVar1 = 1;
    }
    return uVar1;
}
}
