#include "game/save_menu.h"

extern "C" SaveMenu *g_SaveMenu;

extern "C" void SaveMenu_Close(void)
{
    if (g_SaveMenu) {
        g_SaveMenu->done = 1;
        g_SaveMenu = 0;
    }
}
