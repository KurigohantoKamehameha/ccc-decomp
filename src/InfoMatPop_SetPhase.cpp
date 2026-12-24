#include "game/screen_state.h"

extern "C" void InfoMatPop_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
