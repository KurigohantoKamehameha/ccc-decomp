#include "game/screen_state.h"

extern "C" void Osioki_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
