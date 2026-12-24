#include "game/save.h"
struct Ent { const char *pak; const char *tex; };
struct S { const char *f0, *f4; int f8, fC, f10, f14; void Set(const Ent *e, int id) { f0 = e->pak; f4 = e->tex; f14 = id; } };
extern "C" {
extern const Ent D_089B9460[8], D_089B92E0[4];
void Pak_ReleaseByName(const char *);
void Pak_Release(const char *);
void SgAsset_Release(S *);
bool SgAsset_Request(S *asset, int kind, int who)
{
    if (asset->f8 == kind || kind < 0 || kind >= 9 || who > 8)
        return 0;
    if (asset->f10 == 2 && asset->f8 != kind)
    {
        Pak_ReleaseByName(asset->f0);
        Pak_Release(asset->f0);
    }
    SgAsset_Release(asset);
    asset->f8 = kind;
    switch (who)
    {
    case 0:
        asset->f0 = D_089B9460[0].pak;
        asset->f4 = D_089B9460[0].tex;
        asset->f14 = 0x262;
        break;
    case 1:
        asset->f0 = D_089B9460[1].pak;
        asset->f4 = D_089B9460[1].tex;
        asset->f14 = 0x261;
        break;
    case 2:
        asset->f0 = D_089B9460[2].pak;
        asset->f4 = D_089B9460[2].tex;
        asset->f14 = 0x260;
        break;
    case 3:
        asset->f0 = D_089B9460[3].pak;
        asset->f4 = D_089B9460[3].tex;
        asset->f14 = 0x264;
        break;
    case 4:
        asset->f0 = D_089B9460[4].pak;
        asset->f4 = D_089B9460[4].tex;
        asset->f14 = 0x259;
        break;
    case 5:
        asset->f0 = D_089B9460[5].pak;
        asset->f4 = D_089B9460[5].tex;
        asset->f14 = 0x25E;
        break;
    case 6:
        switch (g_Save.f38)
        {
        case 0x11:
            asset->f0 = D_089B92E0[0].pak;
            asset->f4 = D_089B92E0[0].tex;
            asset->f14 = 0x25F;
            break;
        case 0x14:
            asset->f0 = D_089B92E0[3].pak;
            asset->f4 = D_089B92E0[3].tex;
            asset->f14 = 0x25B;
            break;
        case 0x12:
            asset->f0 = D_089B92E0[1].pak;
            asset->f4 = D_089B92E0[1].tex;
            asset->f14 = 0x25A;
            break;
        case 0x13:
            asset->f0 = D_089B92E0[2].pak;
            asset->f4 = D_089B92E0[2].tex;
            asset->f14 = 0x263;
            break;
        }
        break;
    case 7:
        asset->f0 = D_089B9460[6].pak;
        asset->f4 = D_089B9460[6].tex;
        asset->f14 = 0x25D;
        break;
    case 8:
        asset->f0 = D_089B9460[7].pak;
        asset->f4 = D_089B9460[7].tex;
        asset->f14 = 0x25C;
        break;
    }
    asset->f10 = 1;
    return true;
}
}
