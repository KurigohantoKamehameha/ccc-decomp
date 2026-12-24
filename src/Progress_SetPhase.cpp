#include "game/screen_state.h"

extern "C" void Progress_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
