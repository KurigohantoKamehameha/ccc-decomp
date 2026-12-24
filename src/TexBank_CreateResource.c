typedef struct {
    int format;
    int dimensions;
    int bufferWidth;
    int size;
    void *data;
    int f14;
    int f18;
    int f1C;
} SubA;
typedef struct {
    int format;
    int size;
    int f08;
    void *colors;
} SubB;
typedef struct {
    int imageCount;
    int paletteCount;
    SubA *images;
    SubB *palettes;
} Res;
extern unsigned char g_UseEdramTextures;
extern char D_089BE460[1];
int Edram_GetFreeSize(void);
int TexBank_GetResourceSize(Res *);
void *Edram_New(int, const char *, int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void TexBank_DeleteResource(Res *);
Res *TexBank_CreateResource(Res *a0) {
    int err = 0;
    Res *dst;
    int i;
    if (!g_UseEdramTextures) {
        return 0;
    }
    if (Edram_GetFreeSize() < TexBank_GetResourceSize(a0)) {
        return 0;
    }
    dst = (Res *)Edram_New(0x10, D_089BE460, 0x303);
    if (!dst) {
        return 0;
    }
    memset(dst, 0, 0x10);
    dst->images = (SubA *)Edram_New(a0->imageCount * 0x20, D_089BE460, 0x309);
    if (!dst->images) {
        TexBank_DeleteResource(dst);
        return 0;
    }
    memset(dst->images, 0, a0->imageCount * 0x20);
    dst->imageCount = a0->imageCount;
    dst->paletteCount = a0->paletteCount;
    if (dst->images) {
        for (i = 0; i < a0->imageCount; i++) {
            memcpy(&dst->images[i], &a0->images[i], 0x20);
            dst->images[i].data = Edram_New(a0->images[i].size, D_089BE460, 0x31A);
            if (dst->images[i].data) { memcpy(dst->images[i].data, a0->images[i].data, a0->images[i].size); } else { err = 1; break; }
        }
        if (!err) {
            if (a0->paletteCount) {
                dst->palettes = (SubB *)Edram_New(a0->paletteCount * 0x10, D_089BE460, 0x326);
                if (dst->palettes) {
                    memset(dst->palettes, 0, a0->paletteCount * 0x10);
                    for (i = 0; i < a0->paletteCount; i++) {
                        memcpy(&dst->palettes[i], &a0->palettes[i], 0x10);
                        dst->palettes[i].colors = Edram_New(dst->palettes[i].size, D_089BE460, 0x32D);
                        if (dst->palettes[i].colors) { memcpy(dst->palettes[i].colors, a0->palettes[i].colors, dst->palettes[i].size); } else { err = 1; break; }
                    }
                } else {
                    err = 1;
                }
            } else {
                dst->palettes = 0;
            }
        }
    }
    if (err == 1) {
        TexBank_DeleteResource(dst);
        dst = 0;
    }
    return dst;
}
