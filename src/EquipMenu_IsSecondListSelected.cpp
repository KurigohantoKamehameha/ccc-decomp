#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"

int EquipMenu_IsSecondListSelected(EquipMenu *menu)
{
    if ((menu->state.phase < 9) != 0) {
        return 0;
    }
    if ((menu->state.phase < 14) == 0) {
        return 0;
    }
    return 1;
}
