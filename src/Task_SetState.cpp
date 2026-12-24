#include "game/screen_state.h"
#include "game/task_funcs.h"
struct Phase;
struct O;

extern "C" void Task_SetState(Phase *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Task_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
