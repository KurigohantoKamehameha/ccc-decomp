#include "game/funcs.h"

extern "C" {
int Equip_GetOwnedAt(int param_1, unsigned int *param_2);

int Equip_CountOwnedValid(void)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    iVar4 = 0;
    iVar1 = Equip_CountOwned();
    iVar3 = 0;
    if (iVar3 < iVar1) {
        do {
            iVar2 = Equip_GetOwnedAt(iVar3, 0);
            if (iVar2 != 0) {
                iVar4 = iVar4 + 1;
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar1);
    }
    return iVar4;
}
}
