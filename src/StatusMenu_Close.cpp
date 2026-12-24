#include "game/status_menu.h"
#include "game/status_menu_funcs.h"

extern "C" StatusMenu *g_StatusMenu;

void StatusMenu_Close(void)
{
    if (g_StatusMenu) {
        g_StatusMenu->done = 1;
        g_StatusMenu = 0;
    }
}
