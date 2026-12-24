#include "game/screen_state.h"
#include "game/progress_funcs.h"

void Progress_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
