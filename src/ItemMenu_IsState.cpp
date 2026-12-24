#include "game/screen_state.h"
#include "game/item_menu_funcs.h"

bool ItemMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return ItemMenu_StateRefEquals(state, &copy);
}
