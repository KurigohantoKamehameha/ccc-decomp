#include "game/item_param.h"
#include "game/command_funcs.h"

extern "C" {
int sprintf(...);
int memset(...);

unsigned int Command_FormatBoostMp(EquipParam *equip)
{
    unsigned int maxMp;

    if (!equip) {
        return 0;
    }
    maxMp = equip->maxMp;
    memset(0x8a2e2a0, 0, 0x100);
    sprintf(0x8a2e2a0, "boost_mp(%02d);", maxMp);
    {
        int ret_v = 0x8a2e2a0;
        return ret_v;
    }
}
}
