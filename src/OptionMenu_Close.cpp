#include "game/option_menu.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_globals.h"

void OptionMenu_Close(void)
{
    if (g_OptionMenu) {
        g_OptionMenu->done = 1;
        g_OptionMenu = 0;
    }
}
