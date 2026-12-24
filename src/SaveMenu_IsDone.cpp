#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"

int SaveMenu_IsDone(void)
{
    return (*(unsigned int *)&g_SaveMenu) < 1;
}
