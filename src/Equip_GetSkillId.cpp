#include "game/item_param.h"

extern "C" int Equip_GetSkillId(EquipParam *p0)
{
    if (!(p0 != 0)) {
        return -1;
    }
    return p0->skill1;
}
