#include "game/screen_state.h"
#include "game/item_menu.h"
#include "game/file_ref_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/res_table_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/item_menu_globals.h"
extern "C" const ScreenStateFunc ItemMenu_ReleasePack_method;

void ItemMenu_Unload(ItemMenu *menu)
{
    ScrollBar_Release(((char *)&menu->scrollBar));
    MenuIndicator_Release(&menu->indicator);
    Layout_Release((Layout *)(void *)(((char *)&menu->layout)));
    FileRef_Free((FileRef *)(&g_ItemMenuText));
    TexBank_Free(0x135);
    ResTable_Remove(0x406);
    LayoutRes_Unload(0x406);
    ItemMenu_SetState(&menu->state, ItemMenu_ReleasePack_method, 0);
}
