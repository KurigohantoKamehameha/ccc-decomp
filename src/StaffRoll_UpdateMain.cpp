#include "game/screen_state.h"
#include "game/layout.h"
#include "game/staff_roll.h"
#include "game/layout_funcs.h"
#include "game/staff_roll_funcs.h"

extern "C" {
extern const ScreenStateFunc StaffRoll_Unload_method;
extern int g_StaffRollMotionsA[3], g_StaffRollMotionsB[3], g_StaffRollTexBanks[3];

void StaffRoll_UpdateMain(StaffRoll *roll)
{
    unsigned int step;
    Layout *a = &roll->layout;
    int ready = Layout_IsMotionStop(a);
    Layout *b = &roll->layoutB0;
    if (ready && Layout_IsMotionStop(b)) {
        step = ++roll->page;
        if (step >= 3)
            StaffRoll_SetState(&roll->state, StaffRoll_Unload_method, 0);
        else {
            Layout_PlayMotion(a, g_StaffRollMotionsA[step], 1, 0);
            Layout_PlayMotion(b, roll->page[g_StaffRollMotionsB], 1, 0);
            Layout_SetImageBank(a, g_StaffRollTexBanks[roll->page]);
            Layout_SetImageBank(b, g_StaffRollTexBanks[roll->page]);
        }
    }
}
}
