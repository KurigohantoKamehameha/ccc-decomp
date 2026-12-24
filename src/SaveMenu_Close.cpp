#include "game/save_menu.h"
#include "game/save_menu_funcs.h"

extern "C" SaveMenu *g_SaveMenu;

void SaveMenu_Close(void)
{
    if (g_SaveMenu) {
        g_SaveMenu->done = 1;
        g_SaveMenu = 0;
    }
}
