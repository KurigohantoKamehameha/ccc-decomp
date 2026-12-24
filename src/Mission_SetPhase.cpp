#include "game/screen_state.h"
#include "game/mission_funcs.h"

void Mission_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
