#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/equip_menu.h"
extern int g_EquipMenuEqpHelp02Part;
void EquipMenu_UpdateTab(struct EquipMenu *o){ if (o->helpTab == 0) Layout_SetPartNamed(&o->layout, g_EquipMenuEqpHelp02Part, 0x1320008); else if (o->helpTab == 1) Layout_SetPartNamed(&o->layout, g_EquipMenuEqpHelp02Part, 0x1320009); }
