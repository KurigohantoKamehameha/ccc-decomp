#include "game/screen_state.h"

extern "C" void GameFlow_SetLoadState(ScreenState *screenState, int (*fn)(void))
{
    if (screenState->phase == 0 && fn)
        screenState->phase = fn();
}
