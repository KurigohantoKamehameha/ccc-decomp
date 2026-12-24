#include "game/screen_state.h"
#include "game/sg_funcs.h"
struct O;

extern "C" void Sg_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Sg_SetStateRef((ScreenStateRef *)((O *)screenState), &x, b);
}
