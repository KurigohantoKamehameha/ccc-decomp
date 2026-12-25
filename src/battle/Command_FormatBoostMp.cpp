#include "game/item_param.h"
#include "game/command_funcs.h"

extern "C" {
extern char D_089BB8D4[1];
int sprintf(...);
int memset(...);

unsigned int Command_FormatBoostMp(EquipParam *equip)
{
    unsigned int uVar1;

    if (!equip) {
        return 0;
    }
    uVar1 = equip->maxMp;
    memset(0x8a2e2a0, 0, 0x100);
    sprintf(0x8a2e2a0, D_089BB8D4, uVar1);
    {
        int ret_v = 0x8a2e2a0;
        return ret_v;
    }
}
}
