#include "game/screen_state.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/svt_select_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc SvtSelect_Finish_method;

void SvtSelect_Unload(int arg0)
{
    Layout_Release((Layout *)(void *)(arg0 + 0x50));
    TexBank_Free(0x296);
    ResTable_Remove(0x400);
    LayoutRes_Unload(0x402);
    FileRef_Free((FileRef *)&g_SvtSelectText);
    (*(int *)((char *)(&g_SvtSelectText) + 0)) = 0;
    (*(int *)((char *)(&g_SvtSelectText) + 4)) = 0;
    SvtSelect_SetState((ScreenState *)(arg0 + 0xB0), SvtSelect_Finish_method, 0);
}

#ifdef __cplusplus
}
#endif
