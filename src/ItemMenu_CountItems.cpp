#include "game/funcs.h"
struct ItemMenu;

extern "C" int ItemMenu_CountItems(ItemMenu *itemMenu)
{
    return Item_CountOwnedInCategory(2);
}
