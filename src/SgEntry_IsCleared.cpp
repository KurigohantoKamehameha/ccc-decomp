#include "game/flag_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/story_flags.h"

extern "C" {
#define false 0

unsigned char SgEntry_IsCleared(unsigned int param_1)
{
    int iVar1;

    switch (param_1) {
    case 0:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_RIN);
        return iVar1 != 0;
    case 1:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_RANI);
        return iVar1 != 0;
    case 2:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_PASSIONLIP);
        return iVar1 != 0;
    case 3:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_JINAKO);
        return iVar1 != 0;
    case 4:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_ELIZABETH);
        return iVar1 != 0;
    case 5:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_MELTLILITH);
        return iVar1 != 0;
    case 6:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_SERVANT);
        return iVar1 != 0;
    case 7:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_BB);
        return iVar1 != 0;
    case 8:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_KIARA);
        return iVar1 != 0;
    default:
        return false;
    }
}
}
