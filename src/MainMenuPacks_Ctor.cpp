#include "game/character_assets.h"
#include "game/libc_funcs.h"
#include "game/main_menu_packs_funcs.h"

void *MainMenuPacks_Ctor(CharacterAssets *assets)
{
    assets->playerId = -1;
    assets->partnerId = -1;
    assets->state = 0;
    memset(assets, 0, 0x80);
    memset((CharacterAssets *)((char *)&assets->playerTexture), 0, 0x80);
    memset((CharacterAssets *)((char *)&assets->partnerPack), 0, 0x80);
    memset((CharacterAssets *)((char *)&assets->partnerTexture), 0, 0x80);
    return assets;
}
