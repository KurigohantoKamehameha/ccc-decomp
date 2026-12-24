#include "game/screen_state.h"

extern "C" void StaffRoll_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
