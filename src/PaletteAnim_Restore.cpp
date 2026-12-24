#include "game/palette_anim.h"

struct Y {
    int a, b, c;
    Y *link;
};

extern "C" void PaletteAnim_Restore(PaletteAnim *o)
{
    if (((Y *)o->texture) && ((Y *)o->texture)->link)
        ((Y *)o->texture)->link->link = ((Y *)o->savedClut);
}
