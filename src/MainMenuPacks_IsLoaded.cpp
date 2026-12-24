#include "game/main_menu_packs_funcs.h"

extern "C" void *g_MainMenuPacks;

int MainMenuPacks_IsLoaded(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_IsReady((CharacterAssets *)g_MainMenuPacks);
    return 0;
}
