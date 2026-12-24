#include "game/screen_state.h"

extern "C" void SgDir_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
