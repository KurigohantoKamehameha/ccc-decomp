#include "game/screen_state.h"
#include "game/task_funcs.h"

extern "C" void Task_SetState(ScreenState *state, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Task_SetStateRef((ScreenStateRef *)(state), &x, b);
}
