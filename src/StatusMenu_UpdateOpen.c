#include "game/layout.h"
typedef struct O { char pad[0x50]; Layout l; char pad2[0xF8C - 0x50 - sizeof(Layout)]; char fF8C[0x10]; int fF9C; int fFA0; int fFA4; } O;
int Layout_IsMotionStop(Layout *);
void func_089A40B0(void *, void *, int);
void func_089A40F0(void *, int);
extern char D_089BACF0[1];
void StatusMenu_UpdateOpen(O *o)
{
    switch (o->fF9C) {
    case 0:
        { int m = 6; if (o->fFA4 == 0) m = 5; Layout_PlayMotion(&o->l, m, 0, 0); }
        func_089A40F0(o->fF8C, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            func_089A40B0(o->fF8C, D_089BACF0, 0);
        break;
    }
}
