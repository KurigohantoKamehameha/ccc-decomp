#include "game/funcs.h"
#include "game/equip_menu.h"
#include "game/file_ref_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/res_table_funcs.h"
extern "C" char g_EquipText[];
extern "C" char EquipMenu_ReleasePack_method[];

extern "C" int Equip_Unload(EquipMenu *menu)
{
    MenuIndicator_Release(&menu->indicator);
    Layout_Release((void *)(((int)&menu->layout)));
    FileRef_Free((FileRef *)(&g_EquipText));
    TexBank_Free(0x132);
    ResTable_Remove(0x413);
    LayoutRes_Unload(0x413);
    int result = Task_SetState(((int)&menu->state), (&EquipMenu_ReleasePack_method), 0);
    return result;
}
