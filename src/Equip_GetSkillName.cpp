#include "game/funcs.h"
#include "game/item_param.h"
extern "C" int Equip_GetSkillName(EquipParam *p0)
{
    if (p0 == 0) {
        return 0;
    }
    int result = ChaData_Text0(p0->skill1);
    return result;
}
