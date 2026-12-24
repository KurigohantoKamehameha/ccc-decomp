#include "game/palette_anim.h"

struct Y {
    int a, b, c;
    Y *link;
};

extern "C" void PaletteAnim_Detach(PaletteAnim *o)
{
    if (((Y *)o->texture) && ((Y *)o->texture)->link)
        ((Y *)o->texture)->link->link = ((Y *)o->originalPalette);
    o->texture = 0;
    o->time = 0.0f;
}
