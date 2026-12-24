#include "game/character_assets.h"

extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void MainMenuPacks_Release(void);
void MainMenuPacks_UpdateLoad(CharacterAssets *s)
{
    switch (s->state) {
    case 1:
        if (!Pak_Request(((char *)&s->playerPack), 0, -1, 0, 0) || !Pak_Request(((char *)&s->partnerPack), 0, -1, 0, 0)) {
            s->state = 0;
            MainMenuPacks_Release();
        } else
            s->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->state++;
        break;
    case 3:
        if (TexBank_Load(((char *)&s->playerTexture), (*(int *)&s->playerId) >> 16, 0) && TexBank_Load(((char *)&s->partnerTexture), (*(int *)&s->partnerId) >> 16, 0))
            s->state++;
        break;
    case 4:
        break;
    }
}
