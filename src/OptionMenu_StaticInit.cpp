#include "game/option_menu_funcs.h"

extern "C" {
extern int g_OptionMenuText;

void OptionMenu_StaticInit(void)
{
    int *new_var;
    new_var = &g_OptionMenuText;
    *((int *)(((signed char *)(&g_OptionMenuText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
}
}
