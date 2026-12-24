#include "game/screen_state.h"
#include "game/chara_assets_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/res_table_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/status_menu_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc StatusMenu_ReleasePack_method;

void StatusMenu_Unload(int arg0)
{
    CharaAssets_Free();
    StatusMenu_ReleaseGauges((StatusPlayerPanel *)(arg0 + 0xB0));
    StatusMenu_ReleaseServantGauges((StatusServantPanel *)(arg0 + 0x360));
    StatusMenu_ReleaseExtraPanel(arg0 + 0xB10);
    MenuIndicator_Release((Layout *)(arg0 + 0xF20));
    Layout_Release((Layout *)(void *)(arg0 + 0x50));
    FileRef_Free((FileRef *)&g_StatusMenuText);
    TexBank_Free(0x136);
    ResTable_Remove(0x407);
    LayoutRes_Unload(0x407);
    StatusMenu_SetState((ScreenState *)(arg0 + 0xF8C), StatusMenu_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
