#include "game/screen_state.h"

extern "C" MethodPtr D_089B9FA4;

extern "C" struct ScreenState *SgDirState_Ctor(struct ScreenState *s)
{
    s->current = D_089B9FA4;
    s->previous = D_089B9FA4;
    s->phase = 0;
    return s;
}
