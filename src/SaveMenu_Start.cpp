#include "game/screen_state.h"
#include "game/save_menu.h"
#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"

extern "C" const ScreenStateFunc SaveMenu_UpdateOpen_method;

void SaveMenu_Start(void)
{
    if (g_SaveMenu != 0) {
        int result = SaveMenu_IsState((ScreenState *)((char *)g_SaveMenu + 332), SaveMenu_UpdateOpen_method);
        if (result != 0) {
            if (!(g_SaveMenu->state.phase != 0)) {
                SaveMenu_SetPhase((ScreenState *)((char *)g_SaveMenu + 332), 1);
            }
        }
    }
}
