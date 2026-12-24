#include "game/screen_state.h"
#include "game/staff_roll_funcs.h"

void StaffRoll_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
