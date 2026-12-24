#include "game/item_param.h"
#include "game/equip_funcs.h"
#include "game/skill_funcs.h"

extern "C" {
void Equip_GetEffectIcons(EquipParam *equip, int flag, int *a, int *b)
{
    if (!equip)
        return;
    if (flag == 0) {
        int r = -1;
        if (equip->skill1 >= 0)
            r = Skill_GetIcon(equip->skill1);
        *a = r;
        *b = 0x1340048;
    } else if (flag == 1) {
        *a = 0x1340012;
        *b = -1;
    }
}
}
