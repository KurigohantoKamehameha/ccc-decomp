#include "game/screen_state.h"
#include "game/main_menu_funcs.h"
struct O;

extern "C" void MainMenu_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    MainMenu_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
