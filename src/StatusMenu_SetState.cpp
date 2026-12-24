#include "game/screen_state.h"
#include "game/status_menu_funcs.h"
struct O;

extern "C" void StatusMenu_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    StatusMenu_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
