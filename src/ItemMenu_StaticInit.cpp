#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"

extern "C" {

void ItemMenu_StaticInit(void)
{
    *((int *)(((signed char *)(&g_ItemMenuText)) + 4)) = (*((int *)(((signed char *)(&g_ItemMenuText)) + 0)) = 0);
}
}
