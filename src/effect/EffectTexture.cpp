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

void *EffectTexture_New(int a, signed char id, Texture *textureArg)
{
    struct Out *out = (Out *)EffectHeap_New(0x30);
    struct Texture *texture;
    char *cursor;
    struct TexImage *image;
    Palette *palette;
    unsigned int i;
    texture = textureArg;
    out->id = id;
    cursor = (char *)(textureArg + 1);
    image = (struct TexImage *)cursor;
    cursor += texture->imageCount * sizeof(struct TexImage);
    for (i = 0; i < texture->imageCount; i++) {
        image[i].data = cursor;
        cursor += image[i].size;
    }
    palette = (Palette *)cursor;
    cursor = (char *)(palette + texture->paletteCount);
    for (i = 0; i < texture->paletteCount; i++) {
        palette[i].colors = cursor;
        cursor += palette[i].size;
    }
    if (image->flags & 1) {
        struct Mip *mip = (struct Mip *)cursor;
        cursor += 0x14;
        mip->data = cursor;
        image->palette = mip;
    }
    texture->image = image;
    texture->palette = palette;
    out->width = image->width;
    out->height = ((struct TexImage *)texture->image)->height;
    out->halfWidth = out->width >> 1;
    out->halfHeight = out->height >> 1;
    out->f8 = 8;
    out->data = texture;
    return out;
}

void EffectTexture_Delete(int effectTexture)
{
    if (effectTexture == 0) {
        return;
    }
    EffectHeap_Free((void *)effectTexture);
}

struct Clut {
    unsigned short mode, count;
    char p[8];
    void *data;
};

void EffectTexture_Bind(EffectTexture *effectTexture, signed char arg1)
{
    struct Texture *texture = (Texture *)effectTexture->data;
    if (texture && ((struct TexImage *)texture->image)) {
        if (((struct TexImage *)texture->image)->format >= 4) {
            int loadCount;
            sceGuClutMode(((struct Clut *)texture->palette)->mode, 0, 0xFF, 0);
            loadCount = ((struct Clut *)texture->palette)->count / 16;
            if (((struct Clut *)texture->palette)->mode == 3)
                loadCount *= 2;
            if (loadCount > 0x20)
                loadCount = 0x20;
            sceGuClutLoad(loadCount, ((struct Clut *)texture->palette)->data);
        }
        sceGuTexMode(((struct TexImage *)texture->image)->format, 0, 0, ((struct TexImage *)texture->image)->swizzled);
        sceGuTexImage(0, ((struct TexImage *)texture->image)->width, ((struct TexImage *)texture->image)->height,
            ((struct TexImage *)texture->image)->bufferWidth, ((struct TexImage *)texture->image)->data);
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

void EffectTexture_GetSize(EffectTexture *effectTexture, int *outWidth, int *outHeight)
{
    if (effectTexture == 0) {
        return;
    }
    if (((S2 *)outWidth) == 0) {
        return;
    }
    if (((S3 *)outHeight) == 0) {
        return;
    }
    ((S2 *)outWidth)->value = effectTexture->width;
    ((S3 *)outHeight)->value = effectTexture->height;
}

signed char EffectTexture_GetId(EffectTexture *effectTexture)
{
    return effectTexture->id;
}
