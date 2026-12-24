#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"

void MainMenuPacks_Release(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Unload((CharacterAssets *)g_MainMenuPacks);
}
