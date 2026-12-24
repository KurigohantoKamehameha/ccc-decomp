#include "game/item_param.h"

extern "C" int Equip_IsNotEquipped();
extern "C" int Equip_SetSlot0(int, int);

extern "C" int Equip_TrySetSlot0(EquipParam *equip)
{
    int r0 = Equip_IsNotEquipped();
    if (r0 == 0) {
        return 0;
    }
    int r1 = Equip_SetSlot0(equip->category, equip->id);
    return r1;
}
