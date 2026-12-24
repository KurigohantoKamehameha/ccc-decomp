#include "game/screen_state.h"

extern "C" void InfoMatrix_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
