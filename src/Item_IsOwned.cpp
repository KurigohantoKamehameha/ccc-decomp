#include "game/funcs.h"

extern "C" {
int Item_GetOwnedInCategory(int param_1, unsigned int param_2, unsigned int *param_3);

unsigned int Item_IsOwned(int param_1, int param_2)
{
    int iVar1;
    int *piVar2;
    int iVar3;
    unsigned int local_20;

    iVar1 = Item_CountOwnedInCategory(2);
    iVar3 = 0;
    if (iVar3 < iVar1) {
        do {
            local_20 = 0;
            piVar2 = (int *)Item_GetOwnedInCategory(iVar3, 2, &local_20);
            if (((piVar2 != (int *)0x0) && (*piVar2 == param_1)) && (piVar2[1] == param_2)) {
                return 1;
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar1);
    }
    return 0;
}
}
