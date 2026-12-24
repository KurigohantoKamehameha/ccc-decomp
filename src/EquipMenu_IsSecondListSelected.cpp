#include "game/equip_menu.h"

extern "C" int EquipMenu_IsSecondListSelected(EquipMenu *menu)
{
    if ((menu->state.phase < 9) != 0) {
        return 0;
    }
    if ((menu->state.phase < 14) == 0) {
        return 0;
    }
    return 1;
}
