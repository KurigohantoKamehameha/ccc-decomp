#include "game/main_menu_packs_funcs.h"

extern "C" void *g_MainMenuPacks;

int MainMenuPacks_GetPlayerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPlayerId((CharacterAssets *)g_MainMenuPacks);
    return -1;
}
