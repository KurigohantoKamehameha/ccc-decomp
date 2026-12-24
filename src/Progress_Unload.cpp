#include "game/screen_state.h"
#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/progress_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" const ScreenStateFunc Progress_ReleasePack_method;

void Progress_Unload(Progress *progress)
{
    Layout_Release((Layout *)(void *)(((char *)&progress->layout)));
    TexBank_Free(0x192);
    ResTable_Remove(0x443);
    LayoutRes_Unload(0x443);
    Progress_SetState(&progress->state, Progress_ReleasePack_method, 0);
}
