#include "game/character_assets.h"

extern "C" int MainMenuPacks_GetPartnerId(CharacterAssets *assets)
{
    return assets->partnerId;
}
