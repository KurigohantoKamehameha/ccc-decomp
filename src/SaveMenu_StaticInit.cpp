#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"

extern "C" {

void SaveMenu_StaticInit(void)
{
    int *new_var;
    new_var = (int *)&g_SaveMenuText;
    *((int *)(((signed char *)(&g_SaveMenuText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
}
}
