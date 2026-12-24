#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"

int StatusMenu_IsDone(void)
{
    return (*(unsigned int *)&g_StatusMenu) < 1;
}
