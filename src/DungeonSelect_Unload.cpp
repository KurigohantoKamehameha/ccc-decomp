#include "game/screen_state.h"
#include "game/dungeon_select_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc D_089BC790;

void DungeonSelect_Unload(void *arg0)
{
    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0xB0));
    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0x50));
    File_Free((void *)(*(int *)((char *)arg0 + 0x300)));
    Sound_FreeBank((Sound *)g_Sound, 0xA);
    TexBank_Free(0x26C);
    ResTable_Remove(0x42E);
    LayoutRes_Unload(0x42F);
    LayoutRes_Unload(0x42E);
    DungeonSelect_SetState((ScreenState *)(void *)((signed char *)arg0 + 0x110), D_089BC790, 0);
}

#ifdef __cplusplus
}
#endif
