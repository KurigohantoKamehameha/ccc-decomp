#include "game/layout.h"
#include "game/staff_roll.h"

extern "C" {
extern char StaffRoll_Unload_method[1];
extern int g_StaffRollMotionsA[3], g_StaffRollMotionsB[3], g_StaffRollTexBanks[3];
extern int Layout_IsMotionStop(Layout *);
extern void StaffRoll_SetState(void *, char *, void *), Layout_PlayMotion(Layout *, int, int, void *),
    Layout_SetImageBank(Layout *, int);

void StaffRoll_UpdateMain(StaffRoll *roll)
{
    unsigned int step;
    Layout *a = &roll->layout;
    int ready = Layout_IsMotionStop(a);
    Layout *b = &roll->layoutB0;
    if (ready && Layout_IsMotionStop(b)) {
        step = ++roll->page;
        if (step >= 3)
            StaffRoll_SetState(((char *)&roll->state), StaffRoll_Unload_method, 0);
        else {
            Layout_PlayMotion(a, g_StaffRollMotionsA[step], 1, 0);
            Layout_PlayMotion(b, roll->page[g_StaffRollMotionsB], 1, 0);
            Layout_SetImageBank(a, g_StaffRollTexBanks[roll->page]);
            Layout_SetImageBank(b, g_StaffRollTexBanks[roll->page]);
        }
    }
}
}
