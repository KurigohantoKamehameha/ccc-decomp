#include "game/item_menu.h"
#include "game/item_menu_funcs.h"

extern "C" ItemMenu *g_ItemMenu;

void ItemMenu_Close(void)
{
    if (g_ItemMenu) {
        g_ItemMenu->done = 1;
        g_ItemMenu = 0;
    }
}
