#include "game/item_menu_funcs.h"

extern "C" {
extern int g_ItemMenuText;

void ItemMenu_StaticInit(void)
{
    *((int *)(((signed char *)(&g_ItemMenuText)) + 4)) = (*((int *)(((signed char *)(&g_ItemMenuText)) + 0)) = 0);
}
}
