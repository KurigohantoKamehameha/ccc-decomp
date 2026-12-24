#include "game/screen_state.h"
#include "game/dead_end_funcs.h"
struct O;

extern "C" void DeadEnd_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    DeadEnd_SetStateRef((ScreenStateRef *)((O *)screenState), &x, b);
}
