#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"

extern "C" {

void StatusMenu_StaticInit(void)
{
    *((int *)(((signed char *)(&g_StatusMenuText)) + 4)) = (*((int *)(((signed char *)(&g_StatusMenuText)) + 0)) = 0);
}
}
