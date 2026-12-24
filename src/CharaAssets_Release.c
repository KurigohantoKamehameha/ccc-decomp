#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"

typedef struct {
    char playerPack[128];
    char playerTexture[128];
    char partnerPack[128];
    char partnerTexture[128];
    unsigned int playerId;
    unsigned int partnerId;
    int state;
} CharacterAssets;

extern const char s_pack_sta_chara_pack_02d_02d[1], s_interface_chara_sta_cha_02d_02d_txb[1];
extern void CharaAssets_Free(void);
extern int sprintf(char *, const char *, ...);

int CharaAssets_Release(CharacterAssets *assets)
{
    if (assets->state == 2) {
        Pak_ReleaseByName(assets->partnerPack);
        Pak_Release(assets->partnerPack);
        Pak_ReleaseByName(assets->playerPack);
        Pak_Release(assets->playerPack);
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
    case 17: partner = 2; break;
    case 18: partner = 3; break;
    case 19: partner = 4; break;
    case 20: partner = 5; break;
    case 38:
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
