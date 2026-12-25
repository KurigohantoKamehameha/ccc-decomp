#include "game/effect_texture.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_pack_globals.h"
#include "game/effect_texture_funcs.h"
#include "game/psp_funcs.h"
#include "game/texture.h"
#include "game/vfpu_funcs.h"

void EffectTexture_ClearCurrent(void)
{
    (int)sceVfpuMemset((unsigned char *)(&D_08AF0C9C), 0, 0xC);
}

struct Mip {
    int p[4];
    void *data;
};

struct Out {
    struct Texture *data;
    signed char id;
    int f8, width, height, halfWidth, halfHeight;
    char p[0x14];
};

void *EffectTexture_New(int a, signed char b, Texture *t0)
{
    struct Out *o = (Out *)EffectHeap_New(0x30);
    struct Texture *t;
    char *p;
    struct TexImage *img;
    Palette *cl;
    unsigned int i;
    t = t0;
    o->id = b;
    p = (char *)(t0 + 1);
    img = (struct TexImage *)p;
    p += t->imageCount * sizeof(struct TexImage);
    for (i = 0; i < t->imageCount; i++) {
        img[i].data = p;
        p += img[i].size;
    }
    cl = (Palette *)p;
    p = (char *)(cl + t->paletteCount);
    for (i = 0; i < t->paletteCount; i++) {
        cl[i].colors = p;
        p += cl[i].size;
    }
    if (img->flags & 1) {
        struct Mip *m = (struct Mip *)p;
        p += 0x14;
        m->data = p;
        img->palette = m;
    }
    t->image = img;
    t->palette = cl;
    o->width = img->width;
    o->height = ((struct TexImage *)t->image)->height;
    o->halfWidth = o->width >> 1;
    o->halfHeight = o->height >> 1;
    o->f8 = 8;
    o->data = t;
    return o;
}

void EffectTexture_Delete(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectHeap_Free((void *)p0);
    return;
}

struct Clut {
    unsigned short mode, count;
    char p[8];
    void *data;
};

void EffectTexture_Bind(EffectTexture *effectTexture, signed char arg1)
{
    struct Texture *t = (Texture *)effectTexture->data;
    if (t && ((struct TexImage *)t->image)) {
        if (((struct TexImage *)t->image)->format >= 4) {
            int n;
            sceGuClutMode(((struct Clut *)t->palette)->mode, 0, 0xFF, 0);
            n = ((struct Clut *)t->palette)->count / 16;
            if (((struct Clut *)t->palette)->mode == 3)
                n *= 2;
            if (n > 0x20)
                n = 0x20;
            sceGuClutLoad(n, ((struct Clut *)t->palette)->data);
        }
        sceGuTexMode(((struct TexImage *)t->image)->format, 0, 0, ((struct TexImage *)t->image)->swizzled);
        sceGuTexImage(0, ((struct TexImage *)t->image)->width, ((struct TexImage *)t->image)->height,
            ((struct TexImage *)t->image)->bufferWidth, ((struct TexImage *)t->image)->data);
    }
}

struct S2;
struct S3;

struct S2 {
    int value;
};

struct S3 {
    int value;
};

void EffectTexture_GetSize(EffectTexture *effectTexture, int *p1, int *p2)
{
    if (effectTexture == 0) {
        return;
    }
    if (((S2 *)p1) == 0) {
        return;
    }
    if (((S3 *)p2) == 0) {
        return;
    }
    ((S2 *)p1)->value = effectTexture->width;
    ((S3 *)p2)->value = effectTexture->height;
    return;
}

signed char EffectTexture_GetId(EffectTexture *effectTexture)
{
    return effectTexture->id;
}
