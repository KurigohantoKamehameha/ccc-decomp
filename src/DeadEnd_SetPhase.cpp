#include "game/screen_state.h"
#include "game/dead_end_funcs.h"

void DeadEnd_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
