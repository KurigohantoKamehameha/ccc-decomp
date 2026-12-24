#include "game/main_menu_packs_funcs.h"

extern "C" void *g_MainMenuPacks;

int MainMenuPacks_GetPartnerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPartnerId((CharacterAssets *)g_MainMenuPacks);
    return -1;
}
