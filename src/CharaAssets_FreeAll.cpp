#include "game/character_assets.h"
#include "game/chara_assets_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char *g_CharaAssetsPakExt, *g_CharaAssetsPakExt2;

void CharaAssets_FreeAll(CharacterAssets *assets)
{
    char a[128], b[128];
    int n;
    char *s;
    TexBank_Free((*(int *)&assets->partnerId) >> 16);
    TexBank_Free((*(int *)&assets->playerId) >> 16);
    memset(a, 0, 0x80);
    n = strlen(((char *)&assets->playerPack));
    memcpy(a, ((char *)&assets->playerPack), n);
    s = g_CharaAssetsPakExt;
    memcpy(a + n, s, strlen(s));
    Pak_ReleaseByName((int)a);
    Pak_Release((int)a);
    memset(b, 0, 0x80);
    n = strlen(((char *)&assets->partnerPack));
    memcpy(b, ((char *)&assets->partnerPack), n);
    {
        char *d = b + n;
        s = g_CharaAssetsPakExt2;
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
}
