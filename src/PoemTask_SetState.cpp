#include "game/screen_state.h"
#include "game/poem_task_funcs.h"

extern "C" void PoemTask_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    PoemTask_SetStateRef(state, &copy, force);
}
