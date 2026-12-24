#include "game/layout_funcs.h"
typedef struct O { char pad[0x50]; Layout l; char pad2[0xF8C - 0x50 - sizeof(Layout)]; char fF8C[0x10]; int fF9C; int fFA0; int fFA4; } O;
int Layout_IsMotionStop(Layout *);
void StatusMenu_SetState(void *, void *, int);
void StatusMenu_SetPhase(void *, int);
extern char StatusMenu_Unload_method[1];
void StatusMenu_UpdateClose(O *o)
{
    switch (o->fF9C) {
    case 0:
        { int m = 6; if (o->fFA4 == 0) m = 5; Layout_PlayMotion(&o->l, m, 0, 0); }
        StatusMenu_SetPhase(o->fF8C, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            StatusMenu_SetState(o->fF8C, StatusMenu_Unload_method, 0);
        break;
    }
}
