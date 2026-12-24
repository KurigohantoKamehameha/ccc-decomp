#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"

void PaletteAnim_Clear(PaletteAnim *paletteAnim)
{
    paletteAnim->savedClut = 0;
    paletteAnim->originalPalette = 0;
    paletteAnim->texture = 0;
    paletteAnim->time = 0.0f;
}
