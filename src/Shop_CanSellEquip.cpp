#include "game/equip_funcs.h"
#include "game/shop_funcs.h"

extern "C" {
unsigned char Shop_CanSellEquip(int *param_1)
{
    int iVar1;
    unsigned int local_10;
    int local_c;
    if (param_1 == (int *)0x0) {
        return 0;
    }
    iVar1 = Equip_IsEquipped((EquipEntry *)param_1);
    if (iVar1 == 1) {
        local_10 = 0;
        local_c = 0;
        Equip_FindOwned(*param_1, param_1[1], (const EquipParam **)&local_10, &local_c);
        return local_c > 1;
    }
    return 0 < param_1[0x15];
}
}
