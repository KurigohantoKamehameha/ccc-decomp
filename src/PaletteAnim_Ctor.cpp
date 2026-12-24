#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"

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
