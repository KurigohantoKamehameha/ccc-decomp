#include "game/character_assets.h"
#include "game/save.h"
#include "game/funcs.h"
#include "game/protos.h"

extern const char D_089B7C8C[1], D_089B7CA4[1];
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
    int player = g_Save.f8;
    int outfit = g_Save.fC;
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
    sprintf(assets->playerPack, D_089B7C8C, playerPackName, outfit);
    sprintf(assets->playerTexture, D_089B7CA4, assetName, outfit);
    int kind = g_Save.f24;
    int costume = g_Save.f28;
    if (kind == 0x26) costume = 0;
    assetName = Chara_GetSlot(kind);
    if (assetName) {
        sprintf(assets->partnerPack, D_089B7C8C, assetName, costume);
        sprintf(assets->partnerTexture, D_089B7CA4, assetName, costume);
    }

    assets->playerId = !player ? 0x14A : 0x14F;
    assets->playerId += outfit;
    assets->playerId <<= 16;
    switch (kind) {
    case 0x11: assets->partnerId = 0x154; break;
    case 0x12: assets->partnerId = 0x159; break;
    case 0x13: assets->partnerId = 0x15E; break;
    case 0x14: assets->partnerId = 0x163; break;
    case 0x26: assets->partnerId = 0x185; break;
    }
    assets->partnerId += costume;
    assets->partnerId <<= 16;
    int ready = 1;
    assets->state = ready;
    return 1;
}
