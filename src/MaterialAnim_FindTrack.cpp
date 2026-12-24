#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"

extern "C" {
int MaterialAnim_FindTrack(int *param_1, char *param_2)
{
    int iVar1;
    int *piVar2;
    int iVar3;
    int iVar4;

    piVar2 = (int *)*param_1;
    if ((piVar2 == (int *)0x0) || (param_2 == (char *)0x0)) {
        return -1;
    }
    iVar4 = 0;
    if (iVar4 < *piVar2) {
        iVar3 = 0;
        do {
            iVar1 = strcmp((char *)(piVar2[5] + iVar3), param_2);
            if (iVar1 == 0) {
                return iVar4;
            }
            piVar2 = (int *)*param_1;
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + 0x30;
        } while (iVar4 < *piVar2);
    }
    return -1;
}
}
