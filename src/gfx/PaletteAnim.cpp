#include "game/palette_anim.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette.h"
#include "game/palette_anim_funcs.h"
#include "game/palette_funcs.h"
#include "game/texture.h"
#include "game/gu.h"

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
        unsigned short count = palette->count;
        if (palette->format >= GU_FORMAT_8888 && palette->format < GU_FORMAT_CLUT4)
            memcpy(paletteAnim, palette->colors, count << 2);
    }
}

void PaletteAnim_Detach(PaletteAnim *paletteAnim)
{
    if ((Texture *)paletteAnim->texture && ((Texture *)paletteAnim->texture)->palette)
        ((Texture *)paletteAnim->texture)->palette->colors = paletteAnim->originalPalette;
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
    if ((Texture *)paletteAnim->texture && ((Texture *)paletteAnim->texture)->palette) {
        paletteAnim->savedClut = ((Texture *)paletteAnim->texture)->palette->colors;
        ((Texture *)paletteAnim->texture)->palette->colors = paletteAnim;
    }
}

void PaletteAnim_Restore(PaletteAnim *paletteAnim)
{
    if ((Texture *)paletteAnim->texture && ((Texture *)paletteAnim->texture)->palette)
        ((Texture *)paletteAnim->texture)->palette->colors = paletteAnim->savedClut;
}

void PaletteAnim_SetParams(PaletteAnim *paletteAnim, unsigned char row, unsigned char start, unsigned char backwards,
    unsigned char count, float speed)
{
    paletteAnim->row = row;
    paletteAnim->start = start;
    paletteAnim->backwards = backwards;
    paletteAnim->count = count;
    paletteAnim->speed = speed;
}

void PaletteAnim_Clear(PaletteAnim *paletteAnim)
{
    paletteAnim->savedClut = 0;
    paletteAnim->originalPalette = 0;
    paletteAnim->texture = 0;
    paletteAnim->time = 0.0f;
}
