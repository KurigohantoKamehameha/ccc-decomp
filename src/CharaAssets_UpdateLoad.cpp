#include "game/character_assets.h"
#include "game/chara_assets_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);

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
}
