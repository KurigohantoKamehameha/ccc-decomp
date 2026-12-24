#include "game/screen_state.h"

extern "C" void InfoMatrix_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
