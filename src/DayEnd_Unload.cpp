#include "game/screen_state.h"
#include "game/day_end_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"

extern "C" const ScreenStateFunc D_089BBBE8;

void DayEnd_Unload(int p0)
{
    Layout_Release((Layout *)(void *)((p0 + 80)));
    Sound_FreeBank((Sound *)g_Sound, 0x7);
    TexBank_Free(0x271);
    ResTable_Remove(0x43D);
    LayoutRes_Unload(0x43D);
    DayEnd_SetState((ScreenState *)(p0 + 176), D_089BBBE8, 0);
}
