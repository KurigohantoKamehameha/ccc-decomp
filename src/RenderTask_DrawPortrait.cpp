struct Entry88 {
    char pad0[0xC];
    int f0C;
    int f10;
    char pad14[0x170];
    union {
        int f184;
        struct {
            unsigned char r, g, b, a;
        } c;
    } u;
    char pad188[0x48];
    float f1D0;
    float f1D4;
    char pad1D8[8];
};

struct LayoutRes {
    char pad0[0x88];
    Entry88 *f88;
};

struct Info93F {
    int f00;
    int f04;
    int f08;
    char pad0C[0x18];
    int f24;
};

struct TexInfo {
    char pad0[0xC];
    int f0C;
    int f10;
};

extern "C" {
extern int D_08A2A378;
LayoutRes *LayoutRes_Get(int, int);
TexInfo *TexBank_GetImage(int);
void Gfx_DrawSprite(float, float, float, float, float, int, int, int, int, int, int);
}

extern "C" int RenderTask_DrawPortrait(void *a0, Info93F *info) {
    if (info->f04 != -1) {
        LayoutRes *res = LayoutRes_Get(0x20, 1);
        Entry88 *e = &res->f88[info->f24];
        if (e->u.c.a) {
            int hi = info->f04 >> 16;
            int lo = info->f04 & 0xFFFF;
            int bg = hi;
            switch (hi) {
            case 0x87: bg = 0x5A; break;
            case 0x88: bg = 0x5B; break;
            case 0x89: bg = 0x5C; break;
            case 0x8A: bg = 0x7F; break;
            case 0x8B: bg = 0x50; break;
            case 0x8C: bg = 0x51; break;
            case 0x8D: bg = 0x82; break;
            case 0x8E: bg = 0x69; break;
            case 0x8F: bg = 0x52; break;
            case 0x90: bg = 0x81; break;
            case 0x91: bg = 0x7C; break;
            case 0x92: bg = 0x72; break;
            case 0x93: bg = 0x7B; break;
            }
            TexInfo *img = TexBank_GetImage(bg << 16);
            if (img) {
                if (D_08A2A378 < 0)
                    Gfx_DrawSprite(e->f1D0 + (float)img->f0C, e->f1D4 + (float)img->f10, 1.0f, 1.0f, 0.0f, e->u.f184, info->f08, e->f0C, bg << 16, 0, e->f10 + 5);
                else
                    Gfx_DrawSprite(e->f1D0 + (float)img->f0C, e->f1D4 + (float)img->f10, 1.0f, 1.0f, 0.0f, e->u.f184, info->f08, e->f0C, bg << 16, D_08A2A378, e->f10 + 5);
            }
            img = TexBank_GetImage((hi << 16) | lo);
            if (img) {
                if (D_08A2A378 < 0)
                    Gfx_DrawSprite(e->f1D0 + (float)img->f0C, e->f1D4 + (float)img->f10, 1.0f, 1.0f, 0.0f, e->u.f184, info->f08, e->f0C, (hi << 16) | lo, 0, e->f10 + 5);
                else
                    Gfx_DrawSprite(e->f1D0 + (float)img->f0C, e->f1D4 + (float)img->f10, 1.0f, 1.0f, 0.0f, e->u.f184, info->f08, e->f0C, (hi << 16) | lo, D_08A2A378, e->f10 + 5);
            }
        }
    }
    return 1;
}
