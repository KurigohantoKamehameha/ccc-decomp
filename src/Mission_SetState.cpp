#include "game/screen_state.h"
#include "game/mission_funcs.h"
struct O;

extern "C" void Mission_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Mission_SetStateRef((ScreenStateRef *)((O *)screenState), &x, b);
}
