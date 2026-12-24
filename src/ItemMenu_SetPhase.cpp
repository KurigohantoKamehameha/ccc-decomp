#include "game/screen_state.h"

extern "C" void ItemMenu_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
