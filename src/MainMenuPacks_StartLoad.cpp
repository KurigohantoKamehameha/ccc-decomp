#include "game/character_assets.h"
#include "game/save.h"
#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern const char s_pack_mainmenu_s_02d[1], s_interface_mainmenu_main_s_02d_txb[1];
extern const char *g_PlayerPackMan, *g_PlayerPackWma, *g_PlayerPackFem;
extern void MainMenuPacks_Release(void);
extern const char *Chara_GetSlot(int);
extern int sprintf(char *, const char *, ...);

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
    if (kind == 0x26)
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
    case 0x11:
        assets->partnerId = 0x154;
        break;
    case 0x12:
        assets->partnerId = 0x159;
        break;
    case 0x13:
        assets->partnerId = 0x15E;
        break;
    case 0x14:
        assets->partnerId = 0x163;
        break;
    case 0x26:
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
