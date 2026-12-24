#include "game/screen_state.h"
#include "game/file_ref_funcs.h"
#include "game/gallery_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/gallery_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc Gallery_ReleasePack_method;

void Gallery_Unload(int arg0)
{
    Layout_Release((Layout *)(void *)(arg0 + 0x50));
    FileRef_Free((FileRef *)&g_GalleryText);
    (*(int *)((char *)(&g_GalleryText) + 0)) = 0;
    (*(int *)((char *)(&g_GalleryText) + 4)) = 0;
    TexBank_Free(0x2EE);
    ResTable_Remove(0x447);
    LayoutRes_Unload(0x448);
    Gallery_SetState((ScreenState *)(arg0 + 0x100), Gallery_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
