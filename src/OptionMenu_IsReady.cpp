#include "game/screen_state.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_globals.h"

extern "C" const ScreenStateFunc OptionMenu_UpdateOpen_method;

int OptionMenu_IsReady(void)
{
    if ((*(int *)&g_OptionMenu) == 0) {
        return 0;
    }
    int result = OptionMenu_IsState((ScreenState *)((*(int *)&g_OptionMenu) + 2140), OptionMenu_UpdateOpen_method);
    return result;
}
