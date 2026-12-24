#include "game/screen_state.h"
#include "game/poem_task_funcs.h"

bool PoemTask_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return PoemTask_StateRefEquals(state, &copy);
}
