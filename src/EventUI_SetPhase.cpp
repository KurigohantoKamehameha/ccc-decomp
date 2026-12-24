#include "game/screen_state.h"

extern "C" void EventUI_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
