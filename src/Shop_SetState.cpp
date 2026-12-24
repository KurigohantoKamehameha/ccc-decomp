#include "game/screen_state.h"
#include "game/shop_funcs.h"
struct O;

extern "C" void Shop_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Shop_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
