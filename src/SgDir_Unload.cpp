#include "game/screen_state.h"
#include "game/sg_dir.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"
extern "C" const ScreenStateFunc SgDir_Finish_method;

void SgDir_Unload(SgDir *dir)
{
    Layout_Release((Layout *)(void *)(((char *)&dir->layout)));
    Sound_FreeBank((Sound *)g_Sound, 0xD);
    TexBank_Free(0x266);
    ResTable_Remove(0x428);
    LayoutRes_Unload(0x428);
    SgDir_SetState(&dir->state, SgDir_Finish_method, 0);
}
