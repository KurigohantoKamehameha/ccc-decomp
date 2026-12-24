#include "game/option_menu.h"
#include "game/option_menu_funcs.h"

extern "C" OptionMenu *g_OptionMenu;

void OptionMenu_Close(void)
{
    if (g_OptionMenu) {
        g_OptionMenu->done = 1;
        g_OptionMenu = 0;
    }
}
