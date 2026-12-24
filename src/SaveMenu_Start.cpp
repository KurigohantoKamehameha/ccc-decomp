#include "game/save_menu.h"
#include "game/save_menu_funcs.h"

extern "C" SaveMenu *g_SaveMenu;
extern "C" char SaveMenu_UpdateOpen_method[];
extern "C" int SaveMenu_IsState(void *, void *);

void SaveMenu_Start(void)
{
    if (g_SaveMenu != 0) {
        int result = SaveMenu_IsState(((char *)g_SaveMenu + 332), (&SaveMenu_UpdateOpen_method));
        if (result != 0) {
            if (!(g_SaveMenu->state.phase != 0)) {
                SaveMenu_SetPhase((ScreenState *)((char *)g_SaveMenu + 332), 1);
            }
        }
    }
}
