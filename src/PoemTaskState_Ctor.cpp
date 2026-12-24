#include "game/screen_state.h"

extern "C" MethodPtr D_089BD664;

extern "C" struct ScreenState *PoemTaskState_Ctor(struct ScreenState *s)
{
    s->current = D_089BD664;
    s->previous = D_089BD664;
    s->phase = 0;
    return s;
}
