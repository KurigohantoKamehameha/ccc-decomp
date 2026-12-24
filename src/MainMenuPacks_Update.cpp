#include "game/main_menu_packs_funcs.h"

extern "C" void *g_MainMenuPacks;

void MainMenuPacks_Update(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_UpdateLoad((CharacterAssets *)g_MainMenuPacks);
}
