#include "game/screen_state.h"
#include "game/save_menu_funcs.h"

extern "C" int g_SaveMenu;
extern "C" const ScreenStateFunc SaveMenu_UpdateOpen_method;

int SaveMenu_IsReady(void)
{
    if (g_SaveMenu == 0) {
        return 0;
    }
    int result = SaveMenu_IsState((ScreenState *)(g_SaveMenu + 332), SaveMenu_UpdateOpen_method);
    return result;
}
