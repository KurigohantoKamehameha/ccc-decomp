#include "game/equip_funcs.h"

int Equip_GetBoostedMpSlot0(EquipEntry *equipEntry, int b, int c, int d)
{
    return Equip_GetBoostedMp((EquipParam *)equipEntry, (EquipParam *)Equip_GetSlot0());
}
