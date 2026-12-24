#include "game/screen_state.h"
#include "game/game_flow_funcs.h"

void GameFlow_SetLoadState(ScreenState *screenState, int (*fn)(void))
{
    if (screenState->phase == 0 && fn)
        screenState->phase = fn();
}
