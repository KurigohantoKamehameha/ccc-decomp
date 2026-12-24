#include "game/texture.h"

extern "C" {
typedef struct SubB
{
    int format;
    int size;
    int f08;
    void *colors;
} SubB;

extern unsigned char g_UseEdramTextures;
extern char D_089BE460[1];
int Edram_GetFreeSize(void);
int TexBank_GetResourceSize(Texture *);
void *Edram_New(int, const char *, int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void TexBank_DeleteResource(Texture *);

Texture *TexBank_CreateResource(Texture *a0)
{
    int err = 0;
    Texture *dst;
    int i;
    if (!g_UseEdramTextures) {
        return 0;
    }
    if (Edram_GetFreeSize() < TexBank_GetResourceSize(a0)) {
        return 0;
    }
    dst = (Texture *)Edram_New(0x10, D_089BE460, 0x303);
    if (!dst) {
        return 0;
    }
    memset(dst, 0, 0x10);
    dst->image = (TexImage *)Edram_New(a0->imageCount * 0x20, D_089BE460, 0x309);
    if (!((TexImage *)dst->image)) {
        TexBank_DeleteResource(dst);
        return 0;
    }
    memset(((TexImage *)dst->image), 0, a0->imageCount * 0x20);
    dst->imageCount = a0->imageCount;
    dst->paletteCount = a0->paletteCount;
    if (((TexImage *)dst->image)) {
        for (i = 0; i < a0->imageCount; i++) {
            memcpy(&((TexImage *)dst->image)[i], &((TexImage *)a0->image)[i], 0x20);
            ((TexImage *)dst->image)[i].data = Edram_New(((TexImage *)a0->image)[i].size, D_089BE460, 0x31A);
            if (((TexImage *)dst->image)[i].data) {
                memcpy(
                    ((TexImage *)dst->image)[i].data, ((TexImage *)a0->image)[i].data, ((TexImage *)a0->image)[i].size);
            } else {
                err = 1;
                break;
            }
        }
        if (!err) {
            if (a0->paletteCount) {
                dst->palette = (Palette *)(SubB *)Edram_New(a0->paletteCount * 0x10, D_089BE460, 0x326);
                if (((SubB *)dst->palette)) {
                    memset(((SubB *)dst->palette), 0, a0->paletteCount * 0x10);
                    for (i = 0; i < a0->paletteCount; i++) {
                        memcpy(&((SubB *)dst->palette)[i], &((SubB *)a0->palette)[i], 0x10);
                        ((SubB *)dst->palette)[i].colors = Edram_New(((SubB *)dst->palette)[i].size, D_089BE460, 0x32D);
                        if (((SubB *)dst->palette)[i].colors) {
                            memcpy(((SubB *)dst->palette)[i].colors, ((SubB *)a0->palette)[i].colors,
                                ((SubB *)dst->palette)[i].size);
                        } else {
                            err = 1;
                            break;
                        }
                    }
                } else {
                    err = 1;
                }
            } else {
                dst->palette = 0;
            }
        }
    }
    if (err == 1) {
        TexBank_DeleteResource(dst);
        dst = 0;
    }
    return dst;
}
}
