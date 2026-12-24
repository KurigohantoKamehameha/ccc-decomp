#include "game/screen_state.h"

extern "C" void NameEntry_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
