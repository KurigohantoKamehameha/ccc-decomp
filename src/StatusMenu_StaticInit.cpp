#include "game/status_menu_funcs.h"

extern "C" {
extern int g_StatusMenuText;

void StatusMenu_StaticInit(void)
{
    *((int *)(((signed char *)(&g_StatusMenuText)) + 4)) = (*((int *)(((signed char *)(&g_StatusMenuText)) + 0)) = 0);
}
}
