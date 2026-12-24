#include "game/save_menu.h"
#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"

void SaveMenu_Close(void)
{
    if (g_SaveMenu) {
        g_SaveMenu->done = 1;
        g_SaveMenu = 0;
    }
}
