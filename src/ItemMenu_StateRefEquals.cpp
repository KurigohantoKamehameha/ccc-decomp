#include "game/screen_state.h"
#include "game/item_menu_funcs.h"

bool ItemMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
