#include "game/screen_state.h"

extern "C" void Sg_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
