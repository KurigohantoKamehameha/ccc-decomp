#include "game/screen_state.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/option_menu_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc OptionMenu_ReleasePack_method;

void OptionMenu_Unload(int arg0)
{
    MenuIndicator_Release((Layout *)(arg0 + 0x7F0));
    Layout_Release((Layout *)(void *)(arg0 + 0xB0));
    Layout_Release((Layout *)(void *)(arg0 + 0x50));
    FileRef_Free((FileRef *)&g_OptionMenuText);
    TexBank_Free(0x13B);
    ResTable_Remove(0x416);
    ResTable_Remove(0x415);
    LayoutRes_Unload(0x416);
    LayoutRes_Unload(0x415);
    OptionMenu_SetState((ScreenState *)(arg0 + 0x85C), OptionMenu_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
