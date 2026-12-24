#include "game/item_menu.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"

void ItemMenu_Close(void)
{
    if (g_ItemMenu) {
        g_ItemMenu->done = 1;
        g_ItemMenu = 0;
    }
}
