#include "game/screen_state.h"
#include "game/status_menu_funcs.h"

extern "C" int g_StatusMenu;
extern "C" const ScreenStateFunc StatusMenu_UpdateOpen_method;

int StatusMenu_IsReady(void)
{
    if (g_StatusMenu == 0) {
        return 0;
    }
    int result = StatusMenu_IsState((ScreenState *)(g_StatusMenu + 3980), StatusMenu_UpdateOpen_method);
    return result;
}
