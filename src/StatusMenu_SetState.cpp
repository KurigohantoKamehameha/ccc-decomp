#include "game/screen_state.h"
#include "game/status_menu_funcs.h"

extern "C" void StatusMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    StatusMenu_SetStateRef(state, &copy, force);
}
