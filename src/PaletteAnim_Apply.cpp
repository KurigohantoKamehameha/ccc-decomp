#include "game/palette_anim.h"

struct Y {
    int a, b, c;
    Y *link;
};

extern "C" void PaletteAnim_Apply(PaletteAnim *o)
{
    if (((Y *)o->texture) && ((Y *)o->texture)->link) {
        o->savedClut = ((Y *)o->texture)->link->link;
        ((Y *)o->texture)->link->link = (Y *)o;
    }
}
