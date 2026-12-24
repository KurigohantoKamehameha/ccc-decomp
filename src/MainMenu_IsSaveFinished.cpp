#include "game/main_menu_funcs.h"
#include "game/main_menu_globals.h"

unsigned char MainMenu_IsSaveFinished(void)
{
    return g_MainMenu.saveFinished;
}
