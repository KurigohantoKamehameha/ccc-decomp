#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"

int ItemMenu_IsDone(void)
{
    return (*(unsigned int *)&g_ItemMenu) < 1;
}
