#include "game/palette_anim.h"

extern "C" void PaletteAnim_Clear(PaletteAnim *paletteAnim)
{
    paletteAnim->savedClut = 0;
    paletteAnim->originalPalette = 0;
    paletteAnim->texture = 0;
    paletteAnim->time = 0.0f;
}
