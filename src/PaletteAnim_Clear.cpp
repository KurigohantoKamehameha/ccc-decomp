#include "game/palette_anim.h"

extern "C" void PaletteAnim_Clear(PaletteAnim *o)
{
    o->savedClut = 0;
    o->originalPalette = 0;
    o->texture = 0;
    o->time = 0.0f;
}
