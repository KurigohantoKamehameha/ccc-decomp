#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"

int MainMenuPacks_IsLoaded(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_IsReady((CharacterAssets *)g_MainMenuPacks);
    return 0;
}
