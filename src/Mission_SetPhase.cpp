#include "game/screen_state.h"

extern "C" void Mission_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
