#include "game/item_menu.h"
#include "game/state_of.h"

extern "C" void ItemMenu_SetParam(StateOf<ItemMenuParams> *state, const ItemMenuParams *v)
{
    if (*v != state->params) {
        ItemMenuParams *params = &state->params;
        *params = *v;
    }
}
