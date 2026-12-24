#include "game/screen_state.h"
#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"

extern "C" const ScreenStateFunc StatusMenu_UpdateOpen_method;

int StatusMenu_IsReady(void)
{
    if ((*(int *)&g_StatusMenu) == 0) {
        return 0;
    }
    int result = StatusMenu_IsState((ScreenState *)((*(int *)&g_StatusMenu) + 3980), StatusMenu_UpdateOpen_method);
    return result;
}
