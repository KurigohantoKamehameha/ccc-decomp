#include "game/item_param.h"

unsigned char Equip_IsSame(EquipParam *equip, int *param_2)
{
    unsigned int uVar1;
    if ((equip == ((int *)0x0)) || ((long)(param_2 == ((int *)0x0)))) {
        return 0;
    }
    uVar1 = 0;
    if (((equip->category) == (*param_2)) && (equip->id == param_2[1])) {
        uVar1 = 1;
    }
    return uVar1;
}
