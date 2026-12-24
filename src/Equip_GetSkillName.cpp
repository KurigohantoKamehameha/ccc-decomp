#include "game/item_param.h"
#include "game/cha_data_funcs.h"
#include "game/equip_funcs.h"

int Equip_GetSkillName(EquipParam *equip)
{
    if (equip == 0) {
        return 0;
    }
    int result = (int)ChaData_Text0(equip->skill1);
    return result;
}
