#include "game/equip_menu.h"

extern "C" EquipMenu *g_EquipMenu;

extern "C" void EquipMenu_Close(void)
{
    if (g_EquipMenu) {
        g_EquipMenu->done = 1;
        g_EquipMenu = 0;
    }
}
