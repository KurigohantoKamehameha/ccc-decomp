#include "game/texture.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_texture_funcs.h"

extern "C" {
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
}
