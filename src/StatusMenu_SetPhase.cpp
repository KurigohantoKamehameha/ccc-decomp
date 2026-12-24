#include "game/screen_state.h"

extern "C" void StatusMenu_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
