#include "game/screen_state.h"

extern "C" void SvtSelect_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
