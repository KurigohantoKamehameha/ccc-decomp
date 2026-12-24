#include "game/screen_state.h"
#include "game/save_menu_funcs.h"

bool SaveMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return SaveMenu_StateRefEquals(state, &copy);
}
