#include "game/mission.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mission_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" char Mission_Finish_method[];
extern "C" int Mission_SetState(void *, void *, int);

int Mission_Unload(Mission *mission)
{
    Layout_Release((Layout *)(void *)(((char *)&mission->layout)));
    TexBank_Free(0x272);
    ResTable_Remove(0x43E);
    LayoutRes_Unload(0x43E);
    int result = Mission_SetState(((char *)&mission->state), (&Mission_Finish_method), 0);
    return result;
}
