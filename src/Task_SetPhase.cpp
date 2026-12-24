#include "game/screen_state.h"

extern "C" void Task_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
