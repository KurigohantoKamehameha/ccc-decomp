#include "game/funcs.h"

extern "C" int ItemMenu_CountItems(void)
{
    return Item_CountOwnedInCategory(2);
}
