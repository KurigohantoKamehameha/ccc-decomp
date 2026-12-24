#include "game/layout_funcs.h"

extern "C" {
typedef struct O {
    char pad[0x50];
    Layout l;
    char pad2[0xF8C - 0x50 - sizeof(Layout)];
    char state[0x10];
    int phase;
    int fFA0;
    int page;
} O;

int Layout_IsMotionStop(Layout *);
void StatusMenu_SetState(void *, void *, int);
void StatusMenu_SetPhase(void *, int);
extern char StatusMenu_Unload_method[1];

void StatusMenu_UpdateClose(void *oArg)
{
    O *o = (O *)oArg;
    switch (o->phase) {
    case 0: {
        int m = 6;
        if (o->page == 0)
            m = 5;
        Layout_PlayMotion(&o->l, m, 0, 0);
    }
        StatusMenu_SetPhase(o->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            StatusMenu_SetState(o->state, StatusMenu_Unload_method, 0);
        break;
    }
}
}
