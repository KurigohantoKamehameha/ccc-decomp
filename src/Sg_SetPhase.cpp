#include "game/screen_state.h"

extern "C" void Sg_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
