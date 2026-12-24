#include "game/screen_state.h"
#include "game/task_funcs.h"

void Task_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
