#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"

int EquipMenu_IsFirstListSelected(EquipMenu *menu)
{
    if (menu->state.phase < 0) {
        return 0;
    }
    if ((menu->state.phase < 9) == 0) {
        return 0;
    }
    return 1;
}
