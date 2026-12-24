#include "game/main_menu_packs_funcs.h"

extern "C" void *g_MainMenuPacks;

int MainMenuPacks_Request(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_StartLoad((CharacterAssets *)g_MainMenuPacks);
    return 0;
}
