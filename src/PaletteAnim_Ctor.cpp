#include "game/palette_anim.h"

extern "C" PaletteAnim *PaletteAnim_Ctor(PaletteAnim *o)
{
    int i;
    o->index = -1;
    o->savedClut = 0;
    o->originalPalette = 0;
    o->texture = 0;
    o->row = 1;
    o->start = 1;
    o->backwards = 0;
    o->count = 0xF;
    o->speed = 0.1f;
    o->time = 0.0f;
    for (i = 0; i < 256; i++)
        o->colors[i] = 0;
    return o;
}
