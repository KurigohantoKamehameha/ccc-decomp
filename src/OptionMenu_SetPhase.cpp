#include "game/screen_state.h"

extern "C" void OptionMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
