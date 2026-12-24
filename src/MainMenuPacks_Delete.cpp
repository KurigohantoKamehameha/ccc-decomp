#include "game/main_menu_packs_funcs.h"

extern "C" int g_MainMenuPacks;

void MainMenuPacks_Delete(void)
{
    if (g_MainMenuPacks == 0) {
        return;
    }
    MainMenuPacks_Dtor((void *)g_MainMenuPacks, 3);
    g_MainMenuPacks = 0;
}
