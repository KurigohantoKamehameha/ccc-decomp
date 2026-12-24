#include "game/screen_state.h"
#include "game/osioki_funcs.h"
struct O;

extern "C" void Osioki_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Osioki_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
