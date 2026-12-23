struct Ent { const char *pak; const char *tex; };
struct S { const char *f0, *f4; int f8, fC, f10, f14; void Set(const Ent *e, int id) { f0 = e->pak; f4 = e->tex; f14 = id; } };
struct Save { char p[0x38]; int f38; };
extern "C" {
extern const Ent D_089B9460[8], D_089B92E0[4];
extern Save g_Save;
void Pak_ReleaseByName(const char *);
void Pak_Release(const char *);
void SgAsset_Release(S *);
bool SgAsset_Request(S *s, int kind, int who)
{
    if (s->f8 == kind || kind < 0 || kind >= 9 || who > 8)
        return 0;
    if (s->f10 == 2 && s->f8 != kind)
    {
        Pak_ReleaseByName(s->f0);
        Pak_Release(s->f0);
    }
    SgAsset_Release(s);
    s->f8 = kind;
    switch (who)
    {
    case 0:
        s->f0 = D_089B9460[0].pak;
        s->f4 = D_089B9460[0].tex;
        s->f14 = 0x262;
        break;
    case 1:
        s->f0 = D_089B9460[1].pak;
        s->f4 = D_089B9460[1].tex;
        s->f14 = 0x261;
        break;
    case 2:
        s->f0 = D_089B9460[2].pak;
        s->f4 = D_089B9460[2].tex;
        s->f14 = 0x260;
        break;
    case 3:
        s->f0 = D_089B9460[3].pak;
        s->f4 = D_089B9460[3].tex;
        s->f14 = 0x264;
        break;
    case 4:
        s->f0 = D_089B9460[4].pak;
        s->f4 = D_089B9460[4].tex;
        s->f14 = 0x259;
        break;
    case 5:
        s->f0 = D_089B9460[5].pak;
        s->f4 = D_089B9460[5].tex;
        s->f14 = 0x25E;
        break;
    case 6:
        switch (g_Save.f38)
        {
        case 0x11:
            s->f0 = D_089B92E0[0].pak;
            s->f4 = D_089B92E0[0].tex;
            s->f14 = 0x25F;
            break;
        case 0x14:
            s->f0 = D_089B92E0[3].pak;
            s->f4 = D_089B92E0[3].tex;
            s->f14 = 0x25B;
            break;
        case 0x12:
            s->f0 = D_089B92E0[1].pak;
            s->f4 = D_089B92E0[1].tex;
            s->f14 = 0x25A;
            break;
        case 0x13:
            s->f0 = D_089B92E0[2].pak;
            s->f4 = D_089B92E0[2].tex;
            s->f14 = 0x263;
            break;
        }
        break;
    case 7:
        s->f0 = D_089B9460[6].pak;
        s->f4 = D_089B9460[6].tex;
        s->f14 = 0x25D;
        break;
    case 8:
        s->f0 = D_089B9460[7].pak;
        s->f4 = D_089B9460[7].tex;
        s->f14 = 0x25C;
        break;
    }
    s->f10 = 1;
    return true;
}
}
