#include "game/screen_state.h"
#include "game/staff_roll.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/staff_roll_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/staff_roll_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const ScreenStateFunc StaffRoll_ReleasePack_method;

void StaffRoll_Unload(StaffRoll *roll)
{
    int temp_a0;
    unsigned int var_s3;
    void *var_s2;

    Layout_Release((Layout *)(void *)((char *)&roll->layoutB0));
    Layout_Release((Layout *)(void *)((char *)&roll->layout));
    if (EffectSystem_IsOpen() != 0) {
        EffectSystem_Close();
    }
    var_s3 = 0;
    var_s2 = roll;
    do {
        temp_a0 = (*(int *)((char *)var_s2 + 0x130));
        if (temp_a0 != 0) {
            Effect_Delete((Effect *)temp_a0);
            (*(int *)((char *)var_s2 + 0x130)) = 0;
        }
        var_s3 += 1;
        var_s2 = (void *)((signed char *)var_s2 + 4);
    } while (var_s3 < 7U);
    if (g_StaffRollEffectPack != 0) {
        EffectSystem_RemovePack(g_StaffRollEffectPack);
        File_Free((void *)g_StaffRollEffectPack);
    }
    TexBank_Free(0x198);
    TexBank_Free(0x197);
    TexBank_Free(0x196);
    ResTable_Remove(0x445);
    LayoutRes_Unload(0x449);
    LayoutRes_Unload(0x446);
    StaffRoll_SetState((ScreenState *)(void *)((char *)&roll->state), StaffRoll_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
