#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"

struct Y {
    int a, b, c;
    Y *link;
};

void PaletteAnim_Apply(PaletteAnim *paletteAnim)
{
    if (((Y *)paletteAnim->texture) && ((Y *)paletteAnim->texture)->link) {
        paletteAnim->savedClut = ((Y *)paletteAnim->texture)->link->link;
        ((Y *)paletteAnim->texture)->link->link = (Y *)paletteAnim;
    }
}
