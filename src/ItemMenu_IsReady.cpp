#include "game/item_menu_funcs.h"

extern "C" int g_ItemMenu;
extern "C" char ItemMenu_UpdateOpen_method[];
extern "C" int ItemMenu_IsState(int, void *);

int ItemMenu_IsReady(void)
{
    if (g_ItemMenu == 0) {
        return 0;
    }
    int result = ItemMenu_IsState((g_ItemMenu + 2700), (&ItemMenu_UpdateOpen_method));
    return result;
}
