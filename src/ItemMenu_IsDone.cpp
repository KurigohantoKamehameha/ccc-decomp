#include "game/item_menu_funcs.h"

extern "C" unsigned int g_ItemMenu;

int ItemMenu_IsDone(void)
{
    return g_ItemMenu < 1;
}
