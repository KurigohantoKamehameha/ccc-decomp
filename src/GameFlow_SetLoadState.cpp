#include "game/screen_state.h"

extern "C" void GameFlow_SetLoadState(struct ScreenState *s, int (*fn)(void))
{
    if (s->phase == 0 && fn)
        s->phase = fn();
}
