#include "game/palette_anim.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette.h"
#include "game/palette_anim_funcs.h"
#include "game/texture.h"

extern "C" {
extern void Palette_Rotate(Palette *, int, int, int, int);
}

PaletteAnim *PaletteAnim_Ctor(PaletteAnim *paletteAnim)
{
    int i;
    paletteAnim->index = -1;
    paletteAnim->savedClut = 0;
    paletteAnim->originalPalette = 0;
    paletteAnim->texture = 0;
    paletteAnim->row = 1;
    paletteAnim->start = 1;
    paletteAnim->backwards = 0;
    paletteAnim->count = 0xF;
    paletteAnim->speed = 0.1f;
    paletteAnim->time = 0.0f;
    for (i = 0; i < 256; i++)
        paletteAnim->colors[i] = 0;
    return paletteAnim;
}

void PaletteAnim_Dtor(PaletteAnim *paletteAnim, int flag)
{
    if (paletteAnim) {
        paletteAnim->texture = 0;
        if (flag & 1)
            Mem_Free(paletteAnim);
    }
}

void PaletteAnim_SetTexture(PaletteAnim *paletteAnim, Texture *texture)
{
    paletteAnim->texture = texture;
    paletteAnim->originalPalette = ((Palette *)texture->palette)->colors;
    if (((Palette *)texture->palette)) {
        Palette *palette = ((Palette *)texture->palette);
        unsigned short n = palette->count;
        if (palette->format >= 3 && palette->format < 4)
            memcpy(paletteAnim, palette->colors, n << 2);
    }
}

struct Y {
    int a, b, c;
    Y *link;
};

void PaletteAnim_Detach(PaletteAnim *paletteAnim)
{
    if (((Y *)paletteAnim->texture) && ((Y *)paletteAnim->texture)->link)
        ((Y *)paletteAnim->texture)->link->link = ((Y *)paletteAnim->originalPalette);
    paletteAnim->texture = 0;
    paletteAnim->time = 0.0f;
}

void PaletteAnim_Update(PaletteAnim *paletteAnim)
{
    Palette *palette = ((Palette *)paletteAnim->texture);
    if (!palette)
        return;
    if (paletteAnim->time >= 1.0f)
        paletteAnim->time -= 1.0f;
    paletteAnim->time += paletteAnim->speed;
    if (paletteAnim->time < 1.0f)
        return;
    if (!((Palette *)palette->colors))
        return;
    paletteAnim->savedClut = ((Palette *)((Palette *)palette->colors)->colors);
    ((Palette *)palette->colors)->colors = (void *)((Palette *)paletteAnim);
    Palette_Rotate(((Palette *)((Palette *)paletteAnim->texture)->colors), paletteAnim->row, paletteAnim->start,
        paletteAnim->count, paletteAnim->backwards);
    ((Palette *)((Palette *)paletteAnim->texture)->colors)->colors = (void *)((Palette *)paletteAnim->savedClut);
}

void PaletteAnim_Apply(PaletteAnim *paletteAnim)
{
    if (((Y *)paletteAnim->texture) && ((Y *)paletteAnim->texture)->link) {
        paletteAnim->savedClut = ((Y *)paletteAnim->texture)->link->link;
        ((Y *)paletteAnim->texture)->link->link = (Y *)paletteAnim;
    }
}

void PaletteAnim_Restore(PaletteAnim *paletteAnim)
{
    if (((Y *)paletteAnim->texture) && ((Y *)paletteAnim->texture)->link)
        ((Y *)paletteAnim->texture)->link->link = ((Y *)paletteAnim->savedClut);
}

void PaletteAnim_SetParams(
    PaletteAnim *paletteAnim, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float x)
{
    paletteAnim->row = r;
    paletteAnim->start = g;
    paletteAnim->backwards = b;
    paletteAnim->count = a;
    paletteAnim->speed = x;
}

void PaletteAnim_Clear(PaletteAnim *paletteAnim)
{
    paletteAnim->savedClut = 0;
    paletteAnim->originalPalette = 0;
    paletteAnim->texture = 0;
    paletteAnim->time = 0.0f;
}
