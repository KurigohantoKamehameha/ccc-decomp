#include "game/layout.h"
#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern int g_EquipMenuEqpHelp02Part;

void EquipMenu_UpdateTab(EquipMenu *menu)
{
    if (menu->helpTab == 0)
        Layout_SetPartNamed(&menu->layout, (const char *)g_EquipMenuEqpHelp02Part, 0x1320008);
    else if (menu->helpTab == 1)
        Layout_SetPartNamed(&menu->layout, (const char *)g_EquipMenuEqpHelp02Part, 0x1320009);
}
}
