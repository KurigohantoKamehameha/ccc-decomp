#include "game/screen_state.h"
#include "game/svt_select_funcs.h"
struct O;

extern "C" void SvtSelect_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SvtSelect_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
