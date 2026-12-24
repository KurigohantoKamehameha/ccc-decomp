#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"

int MainMenuPacks_GetPlayerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPlayerId((CharacterAssets *)g_MainMenuPacks);
    return -1;
}
