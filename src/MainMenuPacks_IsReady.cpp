#include "game/character_assets.h"
#include "game/main_menu_packs_funcs.h"

int MainMenuPacks_IsReady(CharacterAssets *assets)
{
    return ((unsigned int)(assets->state ^ 4) < 1);
}
