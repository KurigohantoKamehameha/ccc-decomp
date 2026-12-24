#include "game/screen_state.h"
#include "game/equip_menu.h"
#include "game/file_ref_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/res_table_funcs.h"
#include "game/equip_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/equip_globals.h"
extern "C" const ScreenStateFunc EquipMenu_ReleasePack_method;

void Equip_Unload(EquipMenu *menu)
{
    MenuIndicator_Release(&menu->indicator);
    Layout_Release((Layout *)(void *)(((int)&menu->layout)));
    FileRef_Free((FileRef *)(&g_EquipText));
    TexBank_Free(0x132);
    ResTable_Remove(0x413);
    LayoutRes_Unload(0x413);
    Task_SetState(&menu->state, EquipMenu_ReleasePack_method, 0);
}
