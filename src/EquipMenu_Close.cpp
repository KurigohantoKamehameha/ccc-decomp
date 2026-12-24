#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/equip_menu_globals.h"

void EquipMenu_Close(void)
{
    if (g_EquipMenu) {
        g_EquipMenu->done = 1;
        g_EquipMenu = 0;
    }
}
