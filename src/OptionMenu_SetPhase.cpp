#include "game/screen_state.h"

extern "C" void OptionMenu_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
