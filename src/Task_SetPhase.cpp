#include "game/screen_state.h"

extern "C" void Task_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
