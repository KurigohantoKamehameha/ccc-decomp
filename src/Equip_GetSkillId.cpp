#include "game/item_param.h"
#include "game/equip_funcs.h"

int Equip_GetSkillId(EquipParam *equip)
{
    if (!(equip != 0)) {
        return -1;
    }
    return equip->skill1;
}
