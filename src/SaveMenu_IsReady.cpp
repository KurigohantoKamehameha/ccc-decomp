#include "game/save_menu_funcs.h"

extern "C" int g_SaveMenu;
extern "C" char SaveMenu_UpdateOpen_method[];
extern "C" int SaveMenu_IsState(int, void *);

int SaveMenu_IsReady(void)
{
    if (g_SaveMenu == 0) {
        return 0;
    }
    int result = SaveMenu_IsState((g_SaveMenu + 332), (&SaveMenu_UpdateOpen_method));
    return result;
}
