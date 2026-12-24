#include "game/item_menu.h"
#include "game/state_of.h"

extern "C" void ItemMenu_SetParam(void *state, const ItemMenuParams *itemMenuParams)
{
    if (*itemMenuParams != ((StateOf<ItemMenuParams> *)state)->params) {
        ItemMenuParams *params = &((StateOf<ItemMenuParams> *)state)->params;
        *params = *itemMenuParams;
    }
}
