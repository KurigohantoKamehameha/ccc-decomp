#include "game/screen_state.h"
#include "game/sg_funcs.h"

void Sg_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
