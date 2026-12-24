#include "game/screen_state.h"
#include "game/poem_task_state_funcs.h"

extern "C" ScreenStateFunc D_089BD664;

ScreenState *PoemTaskState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089BD664;
    screenState->previous = D_089BD664;
    screenState->phase = 0;
    return screenState;
}
