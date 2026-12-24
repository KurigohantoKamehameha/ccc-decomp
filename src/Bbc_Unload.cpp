#include "game/advice.h"
#include "game/bbc_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" char Advice_ReleasePack_method[];
extern "C" int Advice_SetState(void *, void *, int);

int Bbc_Unload(Advice *advice)
{
    Layout_Release((Layout *)(void *)(((char *)&advice->layout)));
    TexBank_Free(0x194);
    ResTable_Remove(0x444);
    LayoutRes_Unload(0x444);
    int result = Advice_SetState(((char *)&advice->state), (&Advice_ReleasePack_method), 0);
    return result;
}
