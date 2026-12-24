#include "game/item_funcs.h"
#include "game/item_menu_funcs.h"

int ItemMenu_GetItemAt(int p0, int p1, int *arg2)
{
    int result = (int)Item_GetOwnedInCategory(p1, 2, arg2);
    return result;
}
