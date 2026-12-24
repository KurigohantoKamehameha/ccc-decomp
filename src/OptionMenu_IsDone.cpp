#include "game/option_menu_funcs.h"

extern "C" unsigned int g_OptionMenu;

int OptionMenu_IsDone(void)
{
    return g_OptionMenu < 1;
}
