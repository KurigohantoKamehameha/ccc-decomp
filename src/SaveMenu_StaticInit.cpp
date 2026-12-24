#include "game/save_menu_funcs.h"

extern "C" {
extern int g_SaveMenuText;

void SaveMenu_StaticInit(void)
{
    int *new_var;
    new_var = &g_SaveMenuText;
    *((int *)(((signed char *)(&g_SaveMenuText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
}
}
