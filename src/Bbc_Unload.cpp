#include "game/screen_state.h"
#include "game/advice.h"
#include "game/bbc_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/advice_funcs.h"
extern "C" const ScreenStateFunc Advice_ReleasePack_method;

void Bbc_Unload(Advice *advice)
{
    Layout_Release((Layout *)(void *)(((char *)&advice->layout)));
    TexBank_Free(0x194);
    ResTable_Remove(0x444);
    LayoutRes_Unload(0x444);
    Advice_SetState(&advice->state, Advice_ReleasePack_method, 0);
}
