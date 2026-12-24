#include "game/screen_state.h"

extern "C" void MainMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
