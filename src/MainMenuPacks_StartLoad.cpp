#include "game/character_assets.h"
#include "game/save.h"
#include "game/libc_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/pak_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern const char s_pack_mainmenu_s_02d[1], s_interface_mainmenu_main_s_02d_txb[1];
extern const char *g_PlayerPackMan, *g_PlayerPackWma, *g_PlayerPackFem;
extern const char *Chara_GetSlot(int);

int MainMenuPacks_StartLoad(CharacterAssets *assets)
{
    if (assets->state == 2) {
        Pak_ReleaseByName((int)assets->partnerPack);
        Pak_Release((int)assets->partnerPack);
        Pak_ReleaseByName((int)assets->playerPack);
        Pak_Release((int)assets->playerPack);
    }
    MainMenuPacks_Release();
    int player = g_Save.playerId;
    int outfit = g_Save.playerOutfit;
    const char *playerPackName;
    const char *assetName;
    const char *playerTextureName;
    if (!player) {
        playerPackName = g_PlayerPackMan;
        playerTextureName = playerPackName;
    } else {
        playerPackName = g_PlayerPackWma;
        playerTextureName = g_PlayerPackFem;
    }
    assetName = playerTextureName;
    sprintf(assets->playerPack, s_pack_mainmenu_s_02d, playerPackName, outfit);
    sprintf(assets->playerTexture, s_interface_mainmenu_main_s_02d_txb, assetName, outfit);
    int kind = g_Save.servantId;
    int costume = g_Save.servantCostume;
    if (kind == CHARA_ELIZABETH_PARTNER)
        costume = 0;
    assetName = Chara_GetSlot(kind);
    if (assetName) {
        sprintf(assets->partnerPack, s_pack_mainmenu_s_02d, assetName, costume);
        sprintf(assets->partnerTexture, s_interface_mainmenu_main_s_02d_txb, assetName, costume);
    }

    assets->playerId = !player ? 0x14A : 0x14F;
    assets->playerId += outfit;
    assets->playerId <<= 16;
    switch (kind) {
    case CHARA_SABER:
        assets->partnerId = 0x154;
        break;
    case CHARA_ARCHER:
        assets->partnerId = 0x159;
        break;
    case CHARA_CASTER:
        assets->partnerId = 0x15E;
        break;
    case CHARA_GILGAMESH:
        assets->partnerId = 0x163;
        break;
    case CHARA_ELIZABETH_PARTNER:
        assets->partnerId = 0x185;
        break;
    }
    assets->partnerId += costume;
    assets->partnerId <<= 16;
    int ready = 1;
    assets->state = ready;
    return 1;
}
}
