#include "game/layout.h"

typedef struct { char pad[0x50]; Layout a, b; char seq[0x18]; unsigned int step; } State;
extern char StaffRoll_Unload_method[1];
extern int g_StaffRollMotionsA[3],g_StaffRollMotionsB[3],g_StaffRollTexBanks[3];
extern int Layout_IsMotionStop(Layout *);
extern void StaffRoll_SetState(void *,char *,void *), Layout_PlayMotion(Layout *, int, int, void *), Layout_SetImageBank(Layout *, int);
void StaffRoll_UpdateMain(State *s)
{
    unsigned int step;
    Layout *a = &s->a;
    int ready = Layout_IsMotionStop(a);
    Layout *b = &s->b;
    if (ready && Layout_IsMotionStop(b)) {
        step = ++s->step;
        if (step >= 3)
            StaffRoll_SetState(s->seq, StaffRoll_Unload_method, 0);
        else {
            Layout_PlayMotion(a, g_StaffRollMotionsA[step], 1, 0);
            Layout_PlayMotion(b, s->step[g_StaffRollMotionsB], 1, 0);
            Layout_SetImageBank(a, g_StaffRollTexBanks[s->step]);
            Layout_SetImageBank(b, g_StaffRollTexBanks[s->step]);
        }
    }
}
