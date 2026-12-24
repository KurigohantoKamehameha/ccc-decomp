#include "game/equip_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Equip_IsEquipped(EquipEntry *equipEntry)
{
    int temp_s1;
    int temp_s2;

    if ((equipEntry != 0) && ((temp_s2 = Equip_GetSlot0(), temp_s1 = Equip_GetSlot1(),
                                  (Equip_IsSame((EquipParam *)temp_s2, (int *)equipEntry) != 0)) ||
                                 (Equip_IsSame((EquipParam *)temp_s1, (int *)equipEntry) != 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
