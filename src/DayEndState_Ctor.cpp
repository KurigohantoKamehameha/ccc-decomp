#include "game/screen_state.h"

extern "C" MethodPtr D_089BBC50;

extern "C" struct ScreenState *DayEndState_Ctor(struct ScreenState *s)
{
    s->current = D_089BBC50;
    s->previous = D_089BBC50;
    s->phase = 0;
    return s;
}
