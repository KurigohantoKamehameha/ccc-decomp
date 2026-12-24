#include "game/screen_state.h"

extern "C" void StatusMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
