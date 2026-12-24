#include "game/main_menu_funcs.h"

extern "C" char g_MainMenu[];

void *MainMenu_GetInstance(void)
{
    return g_MainMenu;
}
