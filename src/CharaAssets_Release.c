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

extern const char D_089B4C20[1], D_089B4C40[1];
extern void Pak_ReleaseByName(char *);
extern void Pak_Release(char *);
extern void func_08872C90(void);
extern int sprintf(char *, const char *, ...);

int CharaAssets_Release(CharacterAssets *assets)
{
    if (assets->state == 2) {
        Pak_ReleaseByName(assets->partnerPack);
        Pak_Release(assets->partnerPack);
        Pak_ReleaseByName(assets->playerPack);
        Pak_Release(assets->playerPack);
    }
    func_08872C90();
    int player = g_Save.f8 != 0;
    int outfit = g_Save.fC;
    sprintf(assets->playerPack, D_089B4C20, player, outfit);
    sprintf(assets->playerTexture, D_089B4C40, player, outfit);
    int kind = g_Save.f24;
    int partner;
    int costume = g_Save.f28;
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
    sprintf(assets->partnerPack, D_089B4C20, partner, costume);
    sprintf(assets->partnerTexture, D_089B4C40, partner, costume);
    int ready = 1;
    assets->state = ready;
    assets->playerId = 360 + (player + 1) * (unsigned int)outfit;
    assets->playerId <<= 16;
    assets->partnerId = 368 + (partner + 1) * (unsigned int)costume;
    assets->partnerId <<= 16;
    return 1;
}
