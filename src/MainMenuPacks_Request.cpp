#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"

int MainMenuPacks_Request(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_StartLoad((CharacterAssets *)g_MainMenuPacks);
    return 0;
}
