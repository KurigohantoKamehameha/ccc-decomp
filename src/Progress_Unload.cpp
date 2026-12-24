#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/progress_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" char Progress_ReleasePack_method[];
extern "C" int Progress_SetState(void *, void *, int);

int Progress_Unload(Progress *progress)
{
    Layout_Release((Layout *)(void *)(((char *)&progress->layout)));
    TexBank_Free(0x192);
    ResTable_Remove(0x443);
    LayoutRes_Unload(0x443);
    int result = Progress_SetState(((char *)&progress->state), (&Progress_ReleasePack_method), 0);
    return result;
}
