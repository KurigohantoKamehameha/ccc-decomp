#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"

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
