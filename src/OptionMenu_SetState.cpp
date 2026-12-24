#include "game/screen_state.h"
#include "game/option_menu_funcs.h"
struct O;

extern "C" void OptionMenu_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    OptionMenu_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
