#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"

extern "C" EquipMenu *g_EquipMenu;

void EquipMenu_Close(void)
{
    if (g_EquipMenu) {
        g_EquipMenu->done = 1;
        g_EquipMenu = 0;
    }
}
