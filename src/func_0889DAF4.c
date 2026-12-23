#include "game/layout.h"
typedef struct O { char pad[0x50]; Layout l; char pad2[0x230 - 0x50 - sizeof(Layout)]; char f230[0x10]; int f240; } O;
int Layout_IsMotionStop(Layout *);
void func_089A3080(void *, void *, int);
void func_089A30C0(void *, int);
extern char D_089B9218[1];
void func_0889DAF4(O *o)
{
    switch (o->f240) {
    case 0:
        Layout_PlayMotion(&o->l, 5, 0, 0);
        func_089A30C0(o->f230, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            func_089A3080(o->f230, D_089B9218, 0);
        break;
    }
}
