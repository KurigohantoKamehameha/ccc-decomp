#include "game/screen_state.h"
#include "game/progress_funcs.h"
struct O;

extern "C" void Progress_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Progress_SetStateRef((ScreenStateRef *)((O *)screenState), &x, b);
}
