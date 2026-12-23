#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
extern char D_089BBC48[1], D_089BBBD0[1];
void Layout_Setup(Layout *, int, int, int, int, int);
int func_088BBBB0(int);
void DayEnd_SetPhase(void *, int);
void DayEnd_SetState(void *, const char *, int);
typedef struct O { char p[0x50]; Layout lay; char fB0[0x10]; int state; char pC4[4]; int se; } O;
void DayEnd_UpdateOpen(O *o)
{
    switch (o->state) {
    case 0:
        Layout_Setup(&o->lay, 0x43D, 0x43D, 0x271, 1, 1);
        Layout_SetPartNamed(&o->lay, D_089BBC48, 0x134000C);
        Layout_PlayMotion(&o->lay, 0, 1, 0);
        o->se = Se_Play(0x1BE);
        DayEnd_SetPhase(o->fB0, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->lay) == 1 && !func_088BBBB0(o->se))
            DayEnd_SetState(o->fB0, D_089BBBD0, 0);
        break;
    }
}
