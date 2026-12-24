#include "game/screen_state.h"
#include "game/save_menu_funcs.h"

extern "C" void SaveMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SaveMenu_SetStateRef(state, &copy, force);
}
