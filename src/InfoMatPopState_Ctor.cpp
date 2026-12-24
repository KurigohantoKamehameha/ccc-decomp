#include "game/screen_state.h"

extern "C" MethodPtr D_089B71F0;

extern "C" struct ScreenState *InfoMatPopState_Ctor(struct ScreenState *s)
{
    s->current = D_089B71F0;
    s->previous = D_089B71F0;
    s->phase = 0;
    return s;
}
