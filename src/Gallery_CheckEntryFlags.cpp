#include "game/flag_funcs.h"
#include "game/gallery_funcs.h"

extern "C" {
unsigned int Gallery_CheckEntryFlags(unsigned int param_1, int param_2)
{
    int iVar1;
    int iVar2;
    int iVar3;

    if (param_2 != 0) {
        iVar3 = 0;
        iVar2 = 0;
        if (iVar3 < *(int *)(param_2 + 0xc)) {
            do {
                iVar1 = Flag_Get(*(unsigned int *)(*(int *)(param_2 + 8) + iVar2));
                if (iVar1 != 0) {
                    return 1;
                }
                iVar3 = iVar3 + 1;
                iVar2 = iVar2 + 0x14;
            } while (iVar3 < *(int *)(param_2 + 0xc));
        }
    }
    return 0;
}
}
