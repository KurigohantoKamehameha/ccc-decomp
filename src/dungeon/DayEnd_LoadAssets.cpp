#include "game/day_end.h"
#include "game/screen_state.h"
#include "game/day_end_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern const ScreenStateFunc DayEnd_UpdateOpen_method;
extern const ScreenStateFunc DayEnd_Unload_method;

extern int g_DayEndPos[2];

void DayEnd_LoadAssets(DayEnd *dayEnd)
{
    if (dayEnd->step == 0) {
        g_DayEndPos[0] = 0;
        g_DayEndPos[1] = 0;
        if (LayoutRes_Load("interface/dayend/dayend.dat", 0x43D, (void *)1) == 0 ||
            ResTable_Add("interface/dayend/dayend_mot.mob", 0x43D) == 0 ||
            TexBank_Load("interface/dayend/dayend.txb", 0x271, 0) == 0) {
            DayEnd_SetState((ScreenState *)&dayEnd->state, DayEnd_Unload_method, 0);
        } else {
            Sound_LoadBank((Sound *)g_Sound, 7);
            DayEnd_SetState((ScreenState *)&dayEnd->state, DayEnd_UpdateOpen_method, 0);
        }
    }
}
}
