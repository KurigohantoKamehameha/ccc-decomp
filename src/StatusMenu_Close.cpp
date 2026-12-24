#include "game/status_menu.h"

extern "C" StatusMenu *g_StatusMenu;

extern "C" void StatusMenu_Close(void)
{
    if (g_StatusMenu) {
        g_StatusMenu->done = 1;
        g_StatusMenu = 0;
    }
}
