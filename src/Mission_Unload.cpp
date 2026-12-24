#include "game/screen_state.h"
#include "game/mission.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mission_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" const ScreenStateFunc Mission_Finish_method;

void Mission_Unload(Mission *mission)
{
    Layout_Release((Layout *)(void *)(((char *)&mission->layout)));
    TexBank_Free(0x272);
    ResTable_Remove(0x43E);
    LayoutRes_Unload(0x43E);
    Mission_SetState(&mission->state, Mission_Finish_method, 0);
}
