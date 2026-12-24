#include "game/screen_state.h"

extern "C" void DeadEnd_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
