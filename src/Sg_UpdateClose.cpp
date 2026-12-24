#include "game/layout_funcs.h"

extern "C" {
typedef struct O {
    char pad[0x50];
    Layout l;
    char pad2[0x230 - 0x50 - sizeof(Layout)];
    char seq[0x10];
    int phase;
} O;

int Layout_IsMotionStop(Layout *);
void Sg_SetState(void *, void *, int);
void Sg_SetPhase(void *, int);
extern char Sg_Unload_method[1];

void Sg_UpdateClose(void *oArg)
{
    O *o = (O *)oArg;
    switch (o->phase) {
    case 0:
        Layout_PlayMotion(&o->l, 5, 0, 0);
        Sg_SetPhase(o->seq, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            Sg_SetState(o->seq, Sg_Unload_method, 0);
        break;
    }
}
}
