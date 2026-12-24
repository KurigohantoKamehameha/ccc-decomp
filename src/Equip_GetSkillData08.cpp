#include "game/equip_funcs.h"
#include "game/skill_data_funcs.h"

int Equip_GetSkillData08(EquipParam *equipParam)
{
    int r0 = Equip_GetSkillId(equipParam);
    if (r0 < 0) {
        return 0;
    }
    int r1 = SkillData_Get08(r0);
    return r1;
}
