#include "game/funcs.h"

extern "C" int Item_CountOwned(void)
{
    return Item_CountOwnedInCategory(2);
}
