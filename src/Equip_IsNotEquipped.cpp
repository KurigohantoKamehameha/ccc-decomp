#include "game/equip_funcs.h"

extern "C" int Equip_IsSame(int, int);

int Equip_IsNotEquipped(EquipEntry *equipEntry)
{
    if (equipEntry == 0) {
        return 0;
    }
    int r0 = Equip_GetSlot0();
    int r1 = Equip_GetSlot1();
    int r2 = Equip_IsSame(r0, (int)equipEntry);
    if (r2 != 0) {
        return 0;
    }
    int r3 = Equip_IsSame(r1, (int)equipEntry);
    if (r3 != 0) {
        return 0;
    }
    return 1;
}
