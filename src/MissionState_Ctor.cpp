#include "game/screen_state.h"

extern "C" MethodPtr D_089B7DB4;

extern "C" ScreenState *MissionState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089B7DB4;
    screenState->previous = D_089B7DB4;
    screenState->phase = 0;
    return screenState;
}
