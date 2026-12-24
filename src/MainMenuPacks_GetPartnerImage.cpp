#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"

int MainMenuPacks_GetPartnerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPartnerId((CharacterAssets *)g_MainMenuPacks);
    return -1;
}
