#include "game/screen_state.h"
#include "game/poem_task_funcs.h"
struct O;

extern "C" void PoemTask_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    PoemTask_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
