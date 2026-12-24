#include "game/screen_state.h"

extern "C" void InfoMatPop_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
