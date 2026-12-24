#include "game/screen_state.h"

extern "C" void SaveMenu_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
