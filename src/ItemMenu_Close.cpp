#include "game/item_menu.h"

extern "C" ItemMenu *g_ItemMenu;

extern "C" void ItemMenu_Close(void)
{
    if (g_ItemMenu) {
        g_ItemMenu->done = 1;
        g_ItemMenu = 0;
    }
}
