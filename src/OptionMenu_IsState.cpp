#include "game/screen_state.h"
#include "game/option_menu_funcs.h"

bool OptionMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return OptionMenu_StateRefEquals(state, &copy);
}
