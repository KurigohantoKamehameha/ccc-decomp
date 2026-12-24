#include "game/screen_state.h"

extern "C" void Mission_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
