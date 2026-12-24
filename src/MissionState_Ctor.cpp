#include "game/screen_state.h"
#include "game/mission_state_funcs.h"

extern "C" ScreenStateFunc D_089B7DB4;

ScreenState *MissionState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089B7DB4;
    screenState->previous = D_089B7DB4;
    screenState->phase = 0;
    return screenState;
}
