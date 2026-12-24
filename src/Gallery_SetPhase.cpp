#include "game/screen_state.h"

extern "C" void Gallery_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
