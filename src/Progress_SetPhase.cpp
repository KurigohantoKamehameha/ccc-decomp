#include "game/screen_state.h"

extern "C" void Progress_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
