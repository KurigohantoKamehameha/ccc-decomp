#include "game/screen_state.h"

extern "C" void SvtSelect_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
