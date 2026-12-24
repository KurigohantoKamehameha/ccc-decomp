#include "game/screen_state.h"
#include "game/advice_funcs.h"
struct O;

extern "C" void Advice_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Advice_SetStateRef((ScreenStateRef *)((O *)screenState), &x, b);
}
