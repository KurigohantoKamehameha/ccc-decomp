#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"

void MainMenuPacks_Update(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_UpdateLoad((CharacterAssets *)g_MainMenuPacks);
}
