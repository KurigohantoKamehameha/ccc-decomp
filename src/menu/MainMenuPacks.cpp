#include "game/chara_ids.h"
#include "game/character_assets.h"
#include "game/libc_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"
#include "game/mem_funcs.h"
#include "game/pak_funcs.h"
#include "game/save.h"
#include "game/tex_bank_funcs.h"
#include "game/chara_funcs.h"

extern "C" {
extern char *g_MainMenuPakExt;
extern char *g_MainMenuPakExt2;
extern const char *g_PlayerPackMan;
extern const char *g_PlayerPackWma;
extern const char *g_PlayerPackFem;
extern const char s_pack_mainmenu_s_02d[1], s_interface_mainmenu_main_s_02d_txb[1];
}

bool MainMenuPacks_Create(void)
{
    if (!g_MainMenuPacks) {
        struct CharacterAssets *assets = 0;
        struct CharacterAssets *characterAssets = (struct CharacterAssets *)Mem_New(0x20C);
        if (characterAssets) {
            MainMenuPacks_Ctor(characterAssets);
            assets = characterAssets;
        }
        g_MainMenuPacks = assets;
    }
    return g_MainMenuPacks != 0;
}

void MainMenuPacks_Delete(void)
{
    if (g_MainMenuPacks == 0) {
        return;
    }
    MainMenuPacks_Dtor((void *)g_MainMenuPacks, 3);
    g_MainMenuPacks = 0;
}

void MainMenuPacks_Update(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_UpdateLoad((CharacterAssets *)g_MainMenuPacks);
}

int MainMenuPacks_Request(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_StartLoad((CharacterAssets *)g_MainMenuPacks);
    return 0;
}

void MainMenuPacks_Release(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Unload((CharacterAssets *)g_MainMenuPacks);
}

int MainMenuPacks_IsLoaded(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_IsReady((CharacterAssets *)g_MainMenuPacks);
    return 0;
}

int MainMenuPacks_GetPartnerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPartnerId((CharacterAssets *)g_MainMenuPacks);
    return -1;
}

int MainMenuPacks_GetPlayerImage(void)
{
    if (g_MainMenuPacks)
        return MainMenuPacks_GetPlayerId((CharacterAssets *)g_MainMenuPacks);
    return -1;
}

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

void MainMenuPacks_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void MainMenuPacks_UpdateLoad(CharacterAssets *assets)
{
    switch (assets->state) {
    case 1:
        if (!Pak_Request(((char *)&assets->playerPack), 0, -1, 0, 0) ||
            !Pak_Request(((char *)&assets->partnerPack), 0, -1, 0, 0)) {
            assets->state = 0;
            MainMenuPacks_Release();
        } else
            assets->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            assets->state++;
        break;
    case 3:
        if (TexBank_Load(((char *)&assets->playerTexture), (*(int *)&assets->playerId) >> 16, 0) &&
            TexBank_Load(((char *)&assets->partnerTexture), (*(int *)&assets->partnerId) >> 16, 0))
            assets->state++;
        break;
    case 4:
        break;
    }
}

void MainMenuPacks_Poll(int assets)
{
    MainMenuPacks_IsReady((CharacterAssets *)assets);
}

void MainMenuPacks_Unload(CharacterAssets *assets)
{
    char a[128], b[128];
    int n;
    char *s;
    TexBank_Free((*(int *)&assets->partnerId) >> 16);
    TexBank_Free((*(int *)&assets->playerId) >> 16);
    memset(a, 0, 0x80);
    n = strlen(((char *)&assets->playerPack));
    memcpy(a, ((char *)&assets->playerPack), n);
    s = g_MainMenuPakExt;
    memcpy(a + n, s, strlen(s));
    Pak_ReleaseByName((int)a);
    Pak_Release((int)a);
    memset(b, 0, 0x80);
    n = strlen(((char *)&assets->partnerPack));
    memcpy(b, ((char *)&assets->partnerPack), n);
    {
        char *d = b + n;
        s = g_MainMenuPakExt2;
        memcpy(d, s, strlen(s));
    }
    Pak_ReleaseByName((int)b);
    Pak_Release((int)b);
    memset(((char *)&assets->partnerTexture), 0, 0x80);
    memset(((char *)&assets->partnerPack), 0, 0x80);
    memset(((char *)&assets->playerTexture), 0, 0x80);
    memset(((char *)&assets->playerPack), 0, 0x80);
    assets->state = 0;
}

int MainMenuPacks_IsReady(CharacterAssets *assets)
{
    return ((unsigned int)(assets->state ^ 4) < 1);
}

int MainMenuPacks_GetPartnerId(CharacterAssets *assets)
{
    return assets->partnerId;
}

int MainMenuPacks_GetPlayerId(CharacterAssets *assets)
{
    return assets->playerId;
}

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
    assetName = (const char *)Chara_GetSlot(kind);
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
