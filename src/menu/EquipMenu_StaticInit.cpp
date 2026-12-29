#include "game/asset_buffer.h"
#include "game/equip_globals.h"
#include "game/vec.h"
#include "game/equip_menu_funcs.h"
#include "game/layout_globals.h"

extern "C" {

extern char g_EquipGlobalDtorNode[1];
extern Vec2 g_EquipDetailTextSize;
void __record_needed_destruction(void *);

void EquipMenu_StaticInit(void)
{
    Vec2 new_var2;
    float new_var;
    g_EquipText.data = 0;
    g_EquipText.size = 0;
    __record_needed_destruction(g_EquipGlobalDtorNode);
    new_var2 = g_LayoutTextScale;
    new_var = new_var2.x;
    g_EquipDetailTextSize.x = new_var;
    g_EquipDetailTextSize.y = new_var2.y;
}
}
