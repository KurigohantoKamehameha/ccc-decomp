#include "game/screen_state.h"
#include "game/day_end_funcs.h"
struct O;

extern "C" void DayEnd_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    DayEnd_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
