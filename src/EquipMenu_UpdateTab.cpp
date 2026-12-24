#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/equip_menu.h"

extern "C" {
extern int g_EquipMenuEqpHelp02Part;

void EquipMenu_UpdateTab(struct EquipMenu *menu)
{
    if (menu->helpTab == 0)
        Layout_SetPartNamed(&menu->layout, g_EquipMenuEqpHelp02Part, 0x1320008);
    else if (menu->helpTab == 1)
        Layout_SetPartNamed(&menu->layout, g_EquipMenuEqpHelp02Part, 0x1320009);
}
}
