#include "game/screen_state.h"

extern "C" MethodPtr D_089B7DB4;

extern "C" struct ScreenState *MissionState_Ctor(struct ScreenState *s)
{
    s->current = D_089B7DB4;
    s->previous = D_089B7DB4;
    s->phase = 0;
    return s;
}
