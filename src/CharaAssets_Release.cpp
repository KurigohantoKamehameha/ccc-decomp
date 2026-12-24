#include "game/save.h"
#include "game/character_assets.h"
#include "game/chara_assets_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern const char s_pack_sta_chara_pack_02d_02d[1], s_interface_chara_sta_cha_02d_02d_txb[1];

int CharaAssets_Release(CharacterAssets *assets)
{
    if (assets->state == 2) {
        Pak_ReleaseByName((int)assets->partnerPack);
        Pak_Release((int)assets->partnerPack);
        Pak_ReleaseByName((int)assets->playerPack);
        Pak_Release((int)assets->playerPack);
    }
    CharaAssets_Free();
    int player = g_Save.playerId != 0;
    int outfit = g_Save.playerOutfit;
    sprintf(assets->playerPack, s_pack_sta_chara_pack_02d_02d, player, outfit);
    sprintf(assets->playerTexture, s_interface_chara_sta_cha_02d_02d_txb, player, outfit);
    int kind = g_Save.servantId;
    int partner;
    int costume = g_Save.servantCostume;
    partner = 2;
    switch (kind) {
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
    int ready = 1;
    assets->state = ready;
    assets->playerId = 360 + (player + 1) * (unsigned int)outfit;
    assets->playerId <<= 16;
    assets->partnerId = 368 + (partner + 1) * (unsigned int)costume;
    assets->partnerId <<= 16;
    return 1;
}
}
