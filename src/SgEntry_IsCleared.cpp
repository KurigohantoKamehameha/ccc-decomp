#include "game/flag_funcs.h"
#include "game/sg_entry_funcs.h"

extern "C" {
#define false 0

unsigned char SgEntry_IsCleared(unsigned int param_1)
{
    int iVar1;

    switch (param_1) {
    case 0:
        iVar1 = Flag_Get(0x4e);
        return iVar1 != 0;
    case 1:
        iVar1 = Flag_Get(0x4f);
        return iVar1 != 0;
    case 2:
        iVar1 = Flag_Get(0x50);
        return iVar1 != 0;
    case 3:
        iVar1 = Flag_Get(0x51);
        return iVar1 != 0;
    case 4:
        iVar1 = Flag_Get(0x53);
        return iVar1 != 0;
    case 5:
        iVar1 = Flag_Get(0x52);
        return iVar1 != 0;
    case 6:
        iVar1 = Flag_Get(0x54);
        return iVar1 != 0;
    case 7:
        iVar1 = Flag_Get(0x56);
        return iVar1 != 0;
    case 8:
        iVar1 = Flag_Get(0x57);
        return iVar1 != 0;
    default:
        return false;
    }
}
}
