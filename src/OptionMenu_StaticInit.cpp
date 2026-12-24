#include "game/option_menu_funcs.h"
#include "game/option_menu_globals.h"

extern "C" {

void OptionMenu_StaticInit(void)
{
    int *new_var;
    new_var = (int *)&g_OptionMenuText;
    *((int *)(((signed char *)(&g_OptionMenuText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
}
}
