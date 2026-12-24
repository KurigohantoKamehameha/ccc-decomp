#include "game/character_assets.h"

extern "C" {
extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void MainMenuPacks_Release(void);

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
}
