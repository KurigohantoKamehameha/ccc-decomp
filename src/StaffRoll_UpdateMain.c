#include "game/layout.h"

typedef struct { char pad[0x50]; Layout a, b; char seq[0x18]; unsigned int step; } State;
extern char D_089BAB10[1];
extern int D_089BAB38[3],D_089BAB44[3],D_089BAB50[3];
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
            StaffRoll_SetState(s->seq, D_089BAB10, 0);
        else {
            Layout_PlayMotion(a, D_089BAB38[step], 1, 0);
            Layout_PlayMotion(b, s->step[D_089BAB44], 1, 0);
            Layout_SetImageBank(a, D_089BAB50[s->step]);
            Layout_SetImageBank(b, D_089BAB50[s->step]);
        }
    }
}
