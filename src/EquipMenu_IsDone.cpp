#include "game/equip_menu_funcs.h"

extern "C" int g_EquipMenu;

int EquipMenu_IsDone(void)
{
    if (g_EquipMenu != 0) {
        return 0;
    }
    return 1;
}
