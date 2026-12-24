#include "game/screen_state.h"

extern "C" void Gallery_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
