#include "game/screen_state.h"

extern "C" void NameEntry_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
