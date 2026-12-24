#include "game/screen_state.h"
#include "game/save_menu_funcs.h"
struct O;

extern "C" void SaveMenu_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SaveMenu_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
