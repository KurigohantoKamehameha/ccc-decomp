#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/day_end.h"

extern "C" {
extern char D_089BBC48[1], D_089BBBD0[1];
void Layout_Setup(Layout *, int, int, int, int, int);
int Se_IsPlaying(int);
void DayEnd_SetPhase(void *, int);
void DayEnd_SetState(void *, const char *, int);

void DayEnd_UpdateOpen(DayEnd *o)
{
    switch (o->step) {
    case 0:
        Layout_Setup(&o->layout, 0x43D, 0x43D, 0x271, 1, 1);
        Layout_SetPartNamed(&o->layout, (int)D_089BBC48, 0x134000C);
        Layout_PlayMotion(&o->layout, 0, 1, 0);
        o->seHandle = Se_Play(0x1BE);
        DayEnd_SetPhase(o->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->layout) == 1 && !Se_IsPlaying(o->seHandle))
            DayEnd_SetState(o->state, D_089BBBD0, 0);
        break;
    }
}
}
