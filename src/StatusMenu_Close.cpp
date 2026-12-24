#include "game/status_menu.h"
#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"

void StatusMenu_Close(void)
{
    if (g_StatusMenu) {
        g_StatusMenu->done = 1;
        g_StatusMenu = 0;
    }
}
