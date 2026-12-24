#include "game/item_menu.h"
#include "game/state_of.h"
#include "game/item_menu_funcs.h"

void ItemMenu_SetParam(void *state, const ItemMenuParams *itemMenuParams)
{
    if (*itemMenuParams != ((StateOf<ItemMenuParams> *)state)->params) {
        ItemMenuParams *params = &((StateOf<ItemMenuParams> *)state)->params;
        *params = *itemMenuParams;
    }
}
