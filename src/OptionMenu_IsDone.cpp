#include "game/option_menu_funcs.h"
#include "game/option_menu_globals.h"

int OptionMenu_IsDone(void)
{
    return (*(unsigned int *)&g_OptionMenu) < 1;
}
