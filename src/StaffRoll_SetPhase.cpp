#include "game/screen_state.h"

extern "C" void StaffRoll_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
