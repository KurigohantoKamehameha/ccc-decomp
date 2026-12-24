#include "game/equip_funcs.h"

int Equip_IsNotEquipped(EquipEntry *equipEntry)
{
    if (equipEntry == 0) {
        return 0;
    }
    int r0 = Equip_GetSlot0();
    int r1 = Equip_GetSlot1();
    int r2 = Equip_IsSame((EquipParam *)r0, (int *)equipEntry);
    if (r2 != 0) {
        return 0;
    }
    int r3 = Equip_IsSame((EquipParam *)r1, (int *)equipEntry);
    if (r3 != 0) {
        return 0;
    }
    return 1;
}
