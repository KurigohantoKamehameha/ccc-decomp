#include "game/funcs.h"
struct EquipParam;
extern "C" int Equip_GetSkillId();

extern "C" int Equip_GetSkillData08(EquipParam *equipParam)
{
    int r0 = Equip_GetSkillId();
    if (r0 < 0) {
        return 0;
    }
    int r1 = SkillData_Get08(r0);
    return r1;
}
