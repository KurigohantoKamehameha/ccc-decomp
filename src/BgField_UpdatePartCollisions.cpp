#include "game/bg_field_funcs.h"
#include "game/collision_funcs.h"

extern "C" {
void BgField_UpdatePartCollisions(int param_1)
{
    int iVar1;
    int *piVar2;
    int iVar3;
    int iVar4;
    iVar1 = *((int *)(param_1 + 0x1a0));
    iVar4 = 0;
    iVar3 = 0;
    if (iVar4 < iVar1) {
        do {
            piVar2 = (int *)((*((int *)(param_1 + 0x10))) + iVar3);
            if ((piVar2[1] != 0) && ((*piVar2) != 0)) {
                if (!(((*((unsigned int *)((*piVar2) + 0xec))) & 0x10000) == 0)) {
                    Collision_SetEnabled((Collision *)piVar2[2], 0);
                    iVar1 = *((int *)(param_1 + 0x1a0));
                } else {
                    Collision_SetEnabled((Collision *)piVar2[2], 1);
                    iVar1 = *((int *)(param_1 + 0x1a0));
                }
            }
            iVar4 += 1;
            iVar3 = iVar3 + 0xc;
        } while (iVar4 < iVar1);
    }
    return;
}
}
