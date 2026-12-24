#include "game/item_funcs.h"
#include "game/item_menu_funcs.h"

int ItemMenu_CountItems(ItemMenu *itemMenu)
{
    return Item_CountOwnedInCategory(2);
}
