#include "game/save.h"
#include "game/pak_funcs.h"
#include "game/sg_asset_funcs.h"
#include "game/chara_ids.h"

struct Ent {
    const char *pak;
    const char *tex;
};

struct S {
    const char *pakName, *txbName;
    int kind, chara, step, bank;

    void Set(const Ent *e, int id)
    {
        pakName = e->pak;
        txbName = e->tex;
        bank = id;
    }
};

extern "C" {
extern const Ent D_089B9460[8], D_089B92E0[4];

bool SgAsset_Request(void *assetArg, int kind, int who)
{
    S *asset = (S *)assetArg;
    if (asset->kind == kind || kind < 0 || kind >= 9 || who > 8)
        return 0;
    if (asset->step == 2 && asset->kind != kind) {
        Pak_ReleaseByName((int)asset->pakName);
        Pak_Release((int)asset->pakName);
    }
    SgAsset_Release((SgAsset *)asset);
    asset->kind = kind;
    switch (who) {
    case 0:
        asset->pakName = D_089B9460[0].pak;
        asset->txbName = D_089B9460[0].tex;
        asset->bank = 0x262;
        break;
    case 1:
        asset->pakName = D_089B9460[1].pak;
        asset->txbName = D_089B9460[1].tex;
        asset->bank = 0x261;
        break;
    case 2:
        asset->pakName = D_089B9460[2].pak;
        asset->txbName = D_089B9460[2].tex;
        asset->bank = 0x260;
        break;
    case 3:
        asset->pakName = D_089B9460[3].pak;
        asset->txbName = D_089B9460[3].tex;
        asset->bank = 0x264;
        break;
    case 4:
        asset->pakName = D_089B9460[4].pak;
        asset->txbName = D_089B9460[4].tex;
        asset->bank = 0x259;
        break;
    case 5:
        asset->pakName = D_089B9460[5].pak;
        asset->txbName = D_089B9460[5].tex;
        asset->bank = 0x25E;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            asset->pakName = D_089B92E0[0].pak;
            asset->txbName = D_089B92E0[0].tex;
            asset->bank = 0x25F;
            break;
        case CHARA_GILGAMESH:
            asset->pakName = D_089B92E0[3].pak;
            asset->txbName = D_089B92E0[3].tex;
            asset->bank = 0x25B;
            break;
        case CHARA_ARCHER:
            asset->pakName = D_089B92E0[1].pak;
            asset->txbName = D_089B92E0[1].tex;
            asset->bank = 0x25A;
            break;
        case CHARA_CASTER:
            asset->pakName = D_089B92E0[2].pak;
            asset->txbName = D_089B92E0[2].tex;
            asset->bank = 0x263;
            break;
        }
        break;
    case 7:
        asset->pakName = D_089B9460[6].pak;
        asset->txbName = D_089B9460[6].tex;
        asset->bank = 0x25D;
        break;
    case 8:
        asset->pakName = D_089B9460[7].pak;
        asset->txbName = D_089B9460[7].tex;
        asset->bank = 0x25C;
        break;
    }
    asset->step = 1;
    return true;
}
}
