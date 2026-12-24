#include "game/screen_state.h"

extern "C" void SgDir_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
