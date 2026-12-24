#include "game/layout_funcs.h"
typedef struct O { char pad[0x50]; Layout l; char pad2[0x230 - 0x50 - sizeof(Layout)]; char f230[0x10]; int f240; } O;
int Layout_IsMotionStop(Layout *);
void Sg_SetState(void *, void *, int);
void Sg_SetPhase(void *, int);
extern char Sg_Unload_method[1];
void Sg_UpdateClose(O *o)
{
    switch (o->f240) {
    case 0:
        Layout_PlayMotion(&o->l, 5, 0, 0);
        Sg_SetPhase(o->f230, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            Sg_SetState(o->f230, Sg_Unload_method, 0);
        break;
    }
}
