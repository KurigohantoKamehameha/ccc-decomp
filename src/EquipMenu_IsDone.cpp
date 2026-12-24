#include "game/equip_menu_funcs.h"
#include "game/equip_menu_globals.h"

int EquipMenu_IsDone(void)
{
    if (g_EquipMenu != 0) {
        return 0;
    }
    return 1;
}
