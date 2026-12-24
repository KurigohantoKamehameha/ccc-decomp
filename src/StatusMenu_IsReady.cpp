#include "game/status_menu_funcs.h"

extern "C" int g_StatusMenu;
extern "C" char StatusMenu_UpdateOpen_method[];
extern "C" int StatusMenu_IsState(int, void *);

int StatusMenu_IsReady(void)
{
    if (g_StatusMenu == 0) {
        return 0;
    }
    int result = StatusMenu_IsState((g_StatusMenu + 3980), (&StatusMenu_UpdateOpen_method));
    return result;
}
