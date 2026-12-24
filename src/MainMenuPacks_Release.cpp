#include "game/main_menu_packs_funcs.h"

extern "C" void *g_MainMenuPacks;

void MainMenuPacks_Release(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Unload((CharacterAssets *)g_MainMenuPacks);
}
