#include "game/equip_funcs.h"

int Equip_GetBoostedMpSlot0(EquipEntry *equipEntry)
{
    return Equip_GetBoostedMp((EquipParam *)equipEntry, (EquipParam *)Equip_GetSlot0());
}
