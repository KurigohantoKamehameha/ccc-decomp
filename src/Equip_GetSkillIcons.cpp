#include "game/item_param.h"
#include "game/equip_funcs.h"

extern "C" {
void Equip_GetSkillIcons(EquipParam *equip, int param_2, unsigned int *param_3, unsigned int *param_4)
{
    if (equip != 0) {
        if (param_2 == 0) {
            if (equip->skill1 < 0) {
                *param_3 = 0x134000e;
                *param_4 = 0xffffffff;
                return;
            }
            *param_3 = 0x134000e;
            *param_4 = 0x134000e;
            return;
        }
        if (param_2 == 1) {
            *param_3 = 0xffffffff;
            *param_4 = 0xffffffff;
        }
    }
    return;
}
}
