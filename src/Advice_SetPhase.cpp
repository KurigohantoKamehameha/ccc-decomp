#include "game/screen_state.h"

extern "C" void Advice_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
