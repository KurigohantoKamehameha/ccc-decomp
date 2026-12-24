#include "game/option_menu.h"

extern "C" OptionMenu *g_OptionMenu;

extern "C" void OptionMenu_Close(void)
{
    if (g_OptionMenu) {
        g_OptionMenu->done = 1;
        g_OptionMenu = 0;
    }
}
