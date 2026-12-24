#include "game/item_param.h"
#include "game/funcs.h"

#define true 1
#define false 0
int Equip_GetOwnedAt(int param_1, unsigned int *param_2);

unsigned int Equip_GetOwnedCount(EquipParam *equip)
{
    unsigned char bVar1;
    int iVar2;
    int *piVar3;
    unsigned int uVar4;
    int iVar5;
    unsigned int local_20;

    if (equip == (int *)0x0) {
        return 0;
    }
    bVar1 = false;
    local_20 = 0;
    iVar2 = Equip_CountOwned();
    iVar5 = 0;
    if (iVar5 < iVar2) {
        do {
            piVar3 = (int *)Equip_GetOwnedAt(iVar5, &local_20);
            if (((piVar3 != (int *)0x0) && (*piVar3 == equip->category)) && (piVar3[1] == equip->id)) {
                bVar1 = true;
                break;
            }
            iVar5 = iVar5 + 1;
        } while (iVar5 < iVar2);
    }
    uVar4 = 0;
    if (bVar1) {
        uVar4 = local_20;
    }
    return uVar4;
}
