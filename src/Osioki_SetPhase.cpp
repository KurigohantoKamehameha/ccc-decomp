#include "game/screen_state.h"

extern "C" void Osioki_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
