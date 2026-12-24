#include "game/screen_state.h"

extern "C" void SaveMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
