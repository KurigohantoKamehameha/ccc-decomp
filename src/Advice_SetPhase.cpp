#include "game/screen_state.h"
#include "game/advice_funcs.h"

void Advice_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
