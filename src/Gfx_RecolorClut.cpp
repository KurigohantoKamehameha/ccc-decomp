extern "C" {
typedef struct Clut { unsigned short mode; unsigned short count; int f4, f8; void *data; } Clut;
typedef struct Tex { int pad0[3]; Clut *clut; } Tex;
typedef struct Rgba { unsigned char r, g, b, a; } Rgba;
extern int g_RecolorMode;
extern Rgba g_RecolorColor;
#define LUM(r, g, b) ((r) * 0.299f + (g) * 0.587f + (b) * 0.114f)
#define MIX(from, to) ((from) + ((to) - (from)) * g_RecolorColor.r / 255)
#define MIXF(from, to) ((from) + ((to) - (from)) * g_RecolorColor.r / 255.0f)
#define P5551(r, g, b, a) ((a) << 15 | ((b) >> 3) << 10 | ((g) >> 3) << 5 | (r) >> 3)
#define P565(r, g, b) (((b) >> 3) << 11 | ((g) >> 2) << 5 | (r) >> 3)
#define P4444(r, g, b, a) (((a) >> 4) << 12 | ((b) >> 4) << 8 | ((g) >> 4) << 4 | (r) >> 4)
void Gfx_RecolorClut(Tex *tex, int mode, void *dst, void *src) {
    int r, g, b;
    switch (tex->clut->mode) {
    case 3:
        {
            Rgba *s = (Rgba *)src;
            Rgba *d = (Rgba *)dst;
            switch (g_RecolorMode) {
            case 1:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i].r == 0 && s[i].g == 0xFF && s[i].b == 0) {
                        ((int *)d)[i] = 0;
                    } else {
                        d[i].r = g_RecolorColor.r;
                        d[i].g = g_RecolorColor.g;
                        d[i].b = g_RecolorColor.b;
                        d[i].a = s[i].a;
                    }
                }
                break;
            case 2:
                for (int i = 0; i < tex->clut->count; i++) {
                    r = s[i].r;
                    g = s[i].g;
                    b = s[i].b;
                    if (r == 0 && g == 0xFF && b == 0) {
                        ((int *)d)[i] = 0;
                    } else {
                        float lum = LUM(r, g, b);
                        d[i].r = (unsigned char)(lum * (240.0f / 255.0f));
                        d[i].g = (unsigned char)(lum * (200.0f / 255.0f));
                        d[i].b = (unsigned char)(lum * (145.0f / 255.0f));
                        d[i].r = MIX(d[i].r, s[i].r);
                        d[i].g = MIX(d[i].g, s[i].g);
                        d[i].b = MIX(d[i].b, s[i].b);
                        d[i].a = s[i].a;
                    }
                }
                break;
            case 3:
                {
                    Rgba c;
                    for (int i = 0; i < tex->clut->count; i++) {
                        r = s[i].r;
                        g = s[i].g;
                        b = s[i].b;
                        if (r == 0 && g == 0xFF && b == 0) {
                            ((int *)d)[i] = 0;
                        } else {
                            c.b = c.g = c.r = (unsigned char)LUM(r, g, b);
                            d[i].r = MIX(c.r, s[i].r);
                            d[i].g = MIX(c.g, s[i].g);
                            d[i].b = MIX(c.b, s[i].b);
                            d[i].a = s[i].a;
                        }
                    }
                    break;
                }
            }
            break;
        }
    case 1:
        {
            short *s = (short *)src;
            short *d = (short *)dst;
            switch (g_RecolorMode) {
            case 1:
                for (int i = 0; i < tex->clut->count; i++) {
                    d[i] = (s[i] == 0x83E0 || s[i] == 0x3E0) ? 0 : P5551(g_RecolorColor.b, g_RecolorColor.g, g_RecolorColor.r, s[i] >> 15 & 1);
                }
                break;
            case 2:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i] == 0x83E0 || s[i] == 0x3E0) {
                        d[i] = 0;
                    } else {
                        int r = s[i] & 0x1F;
                        int b = s[i] >> 10 & 0x1F;
                        int g = s[i] >> 5 & 0x1F;
                        float lum = LUM(r, g, b);
                        unsigned char tr = (unsigned char)(lum * (240.0f / 255.0f));
                        unsigned char tg = (unsigned char)(lum * (200.0f / 255.0f));
                        unsigned char tb = (unsigned char)(lum * (145.0f / 255.0f));
                        unsigned char nr = MIX(tr, r);
                        unsigned char ng = MIX(tg, g);
                        unsigned char nb = MIX(tb, b);
                        d[i] = P5551(nr, ng, nb, s[i] >> 15 & 1);
                    }
                }
                break;
            case 3:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i] == 0x83E0 || s[i] == 0x3E0) {
                        d[i] = 0;
                    } else {
                        float lum = LUM((s[i] & 0x1F), (s[i] >> 5 & 0x1F), (s[i] >> 10 & 0x1F));
                        unsigned char nr = (unsigned char)MIXF(lum, (s[i] & 0x1F));
                        unsigned char ng = (unsigned char)MIXF(lum, (s[i] >> 5 & 0x1F));
                        unsigned char nb = (unsigned char)MIXF(lum, (s[i] >> 10 & 0x1F));
                        d[i] = P5551(nr, ng, nb, s[i] >> 15 & 1);
                    }
                }
                break;
            }
            break;
        }
    case 0:
        {
            short *s = (short *)src;
            short *d = (short *)dst;
            switch (g_RecolorMode) {
            case 1:
                for (int i = 0; i < tex->clut->count; i++) {
                    d[i] = (s[i] == 0x7E0) ? 0 : P565(g_RecolorColor.b, g_RecolorColor.g, g_RecolorColor.r);
                }
                break;
            case 2:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i] == 0x7E0) {
                        d[i] = 0;
                    } else {
                        int r = s[i] & 0x1F;
                        int b = s[i] >> 11 & 0x1F;
                        int g = s[i] >> 5 & 0x3F;
                        float lum = LUM(r, g, b);
                        unsigned char tr = (unsigned char)(lum * (240.0f / 255.0f));
                        unsigned char tg = (unsigned char)(lum * (200.0f / 255.0f));
                        unsigned char tb = (unsigned char)(lum * (145.0f / 255.0f));
                        unsigned char nr = MIX(tr, r);
                        unsigned char ng = MIX(tg, g);
                        unsigned char nb = MIX(tb, b);
                        d[i] = P565(nr, ng, nb);
                    }
                }
                break;
            case 3:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i] == 0x7E0) {
                        d[i] = 0;
                    } else {
                        float lum = LUM((s[i] & 0x1F), (s[i] >> 5 & 0x3F), (s[i] >> 11 & 0x1F));
                        unsigned char nr = (unsigned char)MIXF(lum, (s[i] & 0x1F));
                        unsigned char ng = (unsigned char)MIXF(lum, (s[i] >> 5 & 0x3F));
                        unsigned char nb = (unsigned char)MIXF(lum, (s[i] >> 11 & 0x1F));
                        d[i] = P565(nr, ng, nb);
                    }
                }
                break;
            }
            break;
        }
    case 2:
        {
            unsigned short *s = (unsigned short *)src;
            unsigned short *d = (unsigned short *)dst;
            switch (g_RecolorMode) {
            case 1:
                for (int i = 0; i < tex->clut->count; i++) {
                    d[i] = (s[i] == 0xF0F0 || s[i] == 0xF0) ? 0 : P4444(g_RecolorColor.r, g_RecolorColor.g, g_RecolorColor.b, (s[i] >> 12 & 0xF) << 4);
                }
                break;
            case 2:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i] == 0xF0F0 || s[i] == 0xF0) {
                        d[i] = 0;
                    } else {
                        int r = s[i] & 0xF;
                        int b = s[i] >> 8 & 0xF;
                        int g = s[i] >> 4 & 0xF;
                        float lum = LUM(r, g, b);
                        unsigned char tr = (unsigned char)(lum * (240.0f / 255.0f));
                        unsigned char tg = (unsigned char)(lum * (200.0f / 255.0f));
                        unsigned char tb = (unsigned char)(lum * (145.0f / 255.0f));
                        unsigned char nr = MIX(tr, r);
                        unsigned char ng = MIX(tg, g);
                        unsigned char nb = MIX(tb, b);
                        d[i] = P4444(nr, ng, nb, s[i] >> 12 & 0xF);
                    }
                }
                break;
            case 3:
                for (int i = 0; i < tex->clut->count; i++) {
                    if (s[i] == 0xF0F0 || s[i] == 0xF0) {
                        d[i] = 0;
                    } else {
                        float lum = LUM((s[i] & 0xF), (s[i] >> 4 & 0xF), (s[i] >> 8 & 0xF));
                        unsigned char nr = (unsigned char)MIXF(lum, (s[i] & 0xF));
                        unsigned char ng = (unsigned char)MIXF(lum, (s[i] >> 4 & 0xF));
                        unsigned char nb = (unsigned char)MIXF(lum, (s[i] >> 8 & 0xF));
                        d[i] = P4444(nr, ng, nb, s[i] >> 12 & 0xF);
                    }
                }
                break;
            }
            break;
        }
    }
}
}
