#include "game/screen_state.h"
#include "game/main_menu_funcs.h"

extern "C" void MainMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    MainMenu_SetStateRef(state, &copy, force);
}
