#include "game/screen_state.h"
#include "game/info_mat_pop_funcs.h"
struct O;

extern "C" void InfoMatPop_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    InfoMatPop_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
