#include "game/funcs.h"
#include "game/item_param.h"

extern "C" int Equip_GetSkillName(EquipParam *equip)
{
    if (equip == 0) {
        return 0;
    }
    int result = ChaData_Text0(equip->skill1);
    return result;
}
