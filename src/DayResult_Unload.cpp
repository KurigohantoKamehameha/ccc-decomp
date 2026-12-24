#include "game/task.h"
#include "game/day_result_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/day_result_globals.h"

struct C : Task {
    int mob;
};

void DayResult_Unload(void)
{
    if (((C *)g_DayResult)) {
        SgPack_Release();
        LayoutRes_Unload(0x36);
        TexBank_Free(0x11B);
        ResTable_Remove(0x17);
        Mob_Delete((Mob *)((C *)g_DayResult)->mob);
        delete ((C *)g_DayResult);
        g_DayResult = 0;
    }
}
