#include "game/item_param.h"
#include "game/equip_funcs.h"

int Equip_TrySetSlot1(EquipParam *equip)
{
    int r0 = Equip_IsNotEquipped((EquipEntry *)equip);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Equip_SetSlot1(equip->category, equip->id);
    return r1;
}
