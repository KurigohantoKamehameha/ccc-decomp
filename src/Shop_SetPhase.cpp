#include "game/screen_state.h"

extern "C" void Shop_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
