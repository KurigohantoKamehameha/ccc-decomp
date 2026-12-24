#include "game/main_menu_funcs.h"
#include "game/main_menu_globals.h"

void *MainMenu_GetInstance(void)
{
    return ((char *)&g_MainMenu);
}
