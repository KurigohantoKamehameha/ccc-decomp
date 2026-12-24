#include "game/item_param.h"

extern "C" int Equip_GetSkillId(EquipParam *equip)
{
    if (!(equip != 0)) {
        return -1;
    }
    return equip->skill1;
}
