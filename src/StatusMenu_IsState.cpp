#include "game/screen_state.h"
#include "game/status_menu_funcs.h"

bool StatusMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return StatusMenu_StateRefEquals(state, &copy);
}
