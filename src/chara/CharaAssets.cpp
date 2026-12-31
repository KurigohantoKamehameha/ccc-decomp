#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/chara_assets_funcs.h"
#include "game/chara_assets_globals.h"
#include "game/chara_ids.h"
#include "game/chara_pack_entry.h"
#include "game/chara_res_funcs.h"
#include "game/character_assets.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/pak_funcs.h"
#include "game/save.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern REF(char) g_CharaAssetsPakExt;
extern REF(char) g_CharaAssetsPakExt2;
extern const char s_pack_sta_chara_pack_02d_02d[UNSIZED], s_interface_chara_sta_cha_02d_02d_txb[UNSIZED];
}

int CharaRes_AllReady(void)
{
    CharaPackEntry *entry = 0;
    int ready = 1;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && !entry->fields.ready) {
            ready = 0;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return ready;
}

bool CharaAssets_Create(void)
{
    if (!g_CharaAssets) {
        struct CharacterAssets *assets = 0;
        struct CharacterAssets *characterAssets = (struct CharacterAssets *)Mem_New(0x20C);
        if (characterAssets) {
            CharaAssets_Ctor(characterAssets);
            assets = characterAssets;
        }
        g_CharaAssets = assets;
    }
    return g_CharaAssets != 0;
}

void CharaAssets_Delete(void)
{
    if (g_CharaAssets == 0) {
        return;
    }
    CharaAssets_Dtor(g_CharaAssets, 3);
    g_CharaAssets = 0;
}

void CharaAssets_Update(void)
{
    if (g_CharaAssets)
        CharaAssets_UpdateLoad(g_CharaAssets);
}

int CharaAssets_Request(void)
{
    if (g_CharaAssets)
        return CharaAssets_StartLoad(g_CharaAssets);
    return 0;
}

void CharaAssets_Free(void)
{
    if (g_CharaAssets)
        CharaAssets_FreeAll(g_CharaAssets);
}

int CharaAssets_IsLoaded(void)
{
    if (g_CharaAssets)
        return CharaAssets_IsReady(g_CharaAssets);
    return 0;
}

int CharaAssets_GetPartnerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPartnerId(g_CharaAssets);
    return -1;
}

int CharaAssets_GetPlayerImage(void)
{
    if (g_CharaAssets)
        return CharaAssets_GetPlayerId(g_CharaAssets);
    return -1;
}

void *CharaAssets_Ctor(CharacterAssets *assets)
{
    assets->playerId = -1;
    assets->partnerId = -1;
    assets->state = 0;
    memset(assets, 0, 0x80);
    memset(&assets->playerTexture, 0, 0x80);
    memset(&assets->partnerPack, 0, 0x80);
    memset(&assets->partnerTexture, 0, 0x80);
    return assets;
}

void CharaAssets_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void CharaAssets_UpdateLoad(CharacterAssets *assets)
{
    switch (assets->state) {
    case 1:
        if (!Pak_Request(assets->playerPack, 0, -1, 0, 0) || !Pak_Request(assets->partnerPack, 0, -1, 0, 0)) {
            assets->state = 0;
            CharaAssets_Free();
        } else {
            ++assets->state;
        }
        break;
    case 2:
        if (!Pak_PendingCount())
            ++assets->state;
        break;
    case 3:
        if (TexBank_Load(assets->playerTexture, (int)assets->playerId >> 16, 0) &&
            TexBank_Load(assets->partnerTexture, (int)assets->partnerId >> 16, 0))
            ++assets->state;
        break;
    case 4:
        break;
    }
}

void CharaAssets_FreeAll(CharacterAssets *assets)
{
    char playerPath[128], partnerPath[128];
    int length;
    char *extension;
    TexBank_Free((*(int *)&assets->partnerId) >> 16);
    TexBank_Free((*(int *)&assets->playerId) >> 16);
    memset(playerPath, 0, 0x80);
    length = strlen((const char *)&assets->playerPack);
    memcpy(playerPath, &assets->playerPack, length);
    extension = g_CharaAssetsPakExt;
    memcpy(playerPath + length, extension, strlen(extension));
    Pak_ReleaseByName((Addr)playerPath);
    Pak_Release((Addr)playerPath);
    memset(partnerPath, 0, 0x80);
    length = strlen((const char *)&assets->partnerPack);
    memcpy(partnerPath, &assets->partnerPack, length);
    {
        char *end = partnerPath + length;
        extension = g_CharaAssetsPakExt2;
        memcpy(end, extension, strlen(extension));
    }
    Pak_ReleaseByName((Addr)partnerPath);
    Pak_Release((Addr)partnerPath);
    memset(&assets->partnerTexture, 0, 0x80);
    memset(&assets->partnerPack, 0, 0x80);
    memset(&assets->playerTexture, 0, 0x80);
    memset(&assets->playerPack, 0, 0x80);
    assets->state = 0;
}

int CharaAssets_IsReady(CharacterAssets *assets)
{
    return ((unsigned int)(assets->state ^ 4) < 1);
}

int CharaAssets_GetPartnerId(CharacterAssets *assets)
{
    return assets->partnerId;
}

int CharaAssets_GetPlayerId(CharacterAssets *assets)
{
    return assets->playerId;
}

int CharaAssets_StartLoad(CharacterAssets *assets)
{
    if (assets->state == 2) {
        Pak_ReleaseByName((Addr)assets->partnerPack);
        Pak_Release((Addr)assets->partnerPack);
        Pak_ReleaseByName((Addr)assets->playerPack);
        Pak_Release((Addr)assets->playerPack);
    }
    CharaAssets_Free();
    int player = g_Save.playerId != 0;
    int outfit = g_Save.playerOutfit;
    sprintf(assets->playerPack, s_pack_sta_chara_pack_02d_02d, player, outfit);
    sprintf(assets->playerTexture, s_interface_chara_sta_cha_02d_02d_txb, player, outfit);
    int servantId = g_Save.servantId;
    int partner;
    int costume = g_Save.servantCostume;
    partner = 2;
    switch (servantId) {
    case CHARA_SABER:
        partner = 2;
        break;
    case CHARA_ARCHER:
        partner = 3;
        break;
    case CHARA_CASTER:
        partner = 4;
        break;
    case CHARA_GILGAMESH:
        partner = 5;
        break;
    case CHARA_ELIZABETH_PARTNER:
        partner = 6;
        costume = 0;
        break;
    }
    sprintf(assets->partnerPack, s_pack_sta_chara_pack_02d_02d, partner, costume);
    sprintf(assets->partnerTexture, s_interface_chara_sta_cha_02d_02d_txb, partner, costume);
    int loading = 1;
    assets->state = loading;
    assets->playerId = 360 + (player + 1) * (unsigned int)outfit;
    assets->playerId <<= 16;
    assets->partnerId = 368 + (partner + 1) * (unsigned int)costume;
    assets->partnerId <<= 16;
    return 1;
}
