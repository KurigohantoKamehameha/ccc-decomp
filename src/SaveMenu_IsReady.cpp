#include "game/screen_state.h"
#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"

extern "C" const ScreenStateFunc SaveMenu_UpdateOpen_method;

int SaveMenu_IsReady(void)
{
    if ((*(int *)&g_SaveMenu) == 0) {
        return 0;
    }
    int result = SaveMenu_IsState((ScreenState *)((*(int *)&g_SaveMenu) + 332), SaveMenu_UpdateOpen_method);
    return result;
}
