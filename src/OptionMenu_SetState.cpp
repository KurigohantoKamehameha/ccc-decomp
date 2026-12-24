#include "game/screen_state.h"
#include "game/option_menu_funcs.h"

extern "C" void OptionMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    OptionMenu_SetStateRef(state, &copy, force);
}
