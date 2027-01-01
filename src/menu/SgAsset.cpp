#include "game/ref.h"
#include "game/addr.h"
#include "game/chara_ids.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/save.h"
#include "game/sg.h"
#include "game/sg_asset_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern REF(const char) g_SgAssetPakExt;
}

SgAsset *SgAsset_Init(SgAsset *asset)
{
    asset->pakName = 0;
    asset->txbName = 0;
    asset->kind = -1;
    asset->chara = 9;
    asset->step = 0;
    asset->bank = -1;
    asset->loaded = 0;
    return asset;
}

void SgAsset_Release(SgAsset *asset)
{
    int isLoaded = SgAsset_IsLoaded(asset);
    int none = -1;
    if (isLoaded && asset->pakName) {
        char path[256];
        memset(path, 0, sizeof(path));
        unsigned int length = strlen((const char *)AS_POINTER(asset->pakName));
        memcpy(path, (const void *)AS_POINTER(asset->pakName), length);
        const char *suffix = g_SgAssetPakExt;
        char *end = path + length;
        unsigned int suffixLength = strlen(suffix);
        memcpy(end, suffix, suffixLength);
        Pak_Release((Addr)path);
    }

    if (asset->bank != none) {
        TexBank_Free(asset->bank);
    }
    asset->bank = none;
    asset->kind = none;
    asset->step = 0;
    asset->txbName = 0;
    asset->pakName = 0;
    asset->loaded = 0;
}

int SgAsset_IsLoaded(SgAsset *asset)
{
    if (!(asset->bank >= 0)) {
        return ((unsigned int)asset->kind < 1);
    }
    Addr result = (Addr)TexBank_Get(asset->bank);
    return (result != 0);
}

void SgAsset_Update(SgAsset *asset)
{
    switch (asset->step) {
    case 4:
        break;
    case 1:
        if (!Pak_Request((char *)AS_POINTER(asset->pakName), 0, -1, 0, 0)) {
            asset->step = 0;
            SgAsset_Release(asset);
        } else
            asset->step++;
        break;
    case 2:
        if (!Pak_PendingCount())
            asset->step++;
        break;
    case 3:
        if (!TexBank_Load((char *)AS_POINTER(asset->txbName), asset->bank, 0)) {
            asset->step = 0;
            SgAsset_Release(asset);
        } else {
            asset->loaded = 1;
            asset->step++;
        }
        break;
    }
}

struct Ent {
    REF(const char) pak;
    REF(const char) tex;
};

extern "C" {
extern const Ent g_SgSpecialPaks[8];
extern const Ent g_SgServantPaks[4];
}

bool SgAsset_Request(SgAsset *asset, int kind, int chara)
{
    if (asset->kind == kind || kind < 0 || kind >= 9 || chara > 8)
        return 0;
    if (asset->step == 2 && asset->kind != kind) {
        Pak_ReleaseByName((int)asset->pakName);
        Pak_Release((int)asset->pakName);
    }
    SgAsset_Release(asset);
    asset->kind = kind;
    switch (chara) {
    case 0:
        asset->pakName = (Addr)(g_SgSpecialPaks[0].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[0].tex);
        asset->bank = 0x262;
        break;
    case 1:
        asset->pakName = (Addr)(g_SgSpecialPaks[1].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[1].tex);
        asset->bank = 0x261;
        break;
    case 2:
        asset->pakName = (Addr)(g_SgSpecialPaks[2].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[2].tex);
        asset->bank = 0x260;
        break;
    case 3:
        asset->pakName = (Addr)(g_SgSpecialPaks[3].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[3].tex);
        asset->bank = 0x264;
        break;
    case 4:
        asset->pakName = (Addr)(g_SgSpecialPaks[4].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[4].tex);
        asset->bank = 0x259;
        break;
    case 5:
        asset->pakName = (Addr)(g_SgSpecialPaks[5].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[5].tex);
        asset->bank = 0x25E;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            asset->pakName = (Addr)(g_SgServantPaks[0].pak);
            asset->txbName = (Addr)(g_SgServantPaks[0].tex);
            asset->bank = 0x25F;
            break;
        case CHARA_GILGAMESH:
            asset->pakName = (Addr)(g_SgServantPaks[3].pak);
            asset->txbName = (Addr)(g_SgServantPaks[3].tex);
            asset->bank = 0x25B;
            break;
        case CHARA_ARCHER:
            asset->pakName = (Addr)(g_SgServantPaks[1].pak);
            asset->txbName = (Addr)(g_SgServantPaks[1].tex);
            asset->bank = 0x25A;
            break;
        case CHARA_CASTER:
            asset->pakName = (Addr)(g_SgServantPaks[2].pak);
            asset->txbName = (Addr)(g_SgServantPaks[2].tex);
            asset->bank = 0x263;
            break;
        }
        break;
    case 7:
        asset->pakName = (Addr)(g_SgSpecialPaks[6].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[6].tex);
        asset->bank = 0x25D;
        break;
    case 8:
        asset->pakName = (Addr)(g_SgSpecialPaks[7].pak);
        asset->txbName = (Addr)(g_SgSpecialPaks[7].tex);
        asset->bank = 0x25C;
        break;
    }
    asset->step = 1;
    return true;
}
