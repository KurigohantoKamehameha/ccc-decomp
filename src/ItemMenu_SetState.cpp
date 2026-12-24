#include "game/screen_state.h"
#include "game/item_menu_funcs.h"

extern "C" void ItemMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    ItemMenu_SetStateRef(state, &copy, force);
}
