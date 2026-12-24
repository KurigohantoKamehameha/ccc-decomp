#include "game/screen_state.h"
#include "game/poem_task_funcs.h"

bool PoemTask_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
