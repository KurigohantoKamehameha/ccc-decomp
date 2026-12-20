#include "game/funcs.h"
extern char D_089BBC48[1], D_089BBBD0[1];
void Layout_Setup(void *, int, int, int, int, int);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionEnd(void *);
int func_088BBBB0(int);
void func_089A43BC(void *, int);
void func_089A437C(void *, const char *, int);
typedef struct O { char p[0x50]; char lay[0x60]; char fB0[0x10]; int state; char pC4[4]; int se; } O;
void func_088C0140(O *o)
{
    switch (o->state) {
    case 0:
        Layout_Setup(o->lay, 0x43D, 0x43D, 0x271, 1, 1);
        Layout_SetPartNamed(o->lay, D_089BBC48, 0x134000C);
        Layout_PlayMotion(o->lay, 0, 1, 0);
        o->se = Se_Play(0x1BE);
        func_089A43BC(o->fB0, 1);
        break;
    case 1:
        if (Layout_IsMotionEnd(o->lay) == 1 && !func_088BBBB0(o->se))
            func_089A437C(o->fB0, D_089BBBD0, 0);
        break;
    }
}
