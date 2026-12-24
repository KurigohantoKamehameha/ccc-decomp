#include "game/screen_state.h"

extern "C" void DeadEnd_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
