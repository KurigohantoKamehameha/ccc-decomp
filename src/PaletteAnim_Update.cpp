#include "game/palette.h"
#include "game/palette_anim.h"

extern "C" void Palette_Rotate(Palette *, int, int, int, int);

extern "C" void PaletteAnim_Update(PaletteAnim *o)
{
    Palette *p = ((Palette *)o->texture);
    if (!p)
        return;
    if (o->time >= 1.0f)
        o->time -= 1.0f;
    o->time += o->speed;
    if (o->time < 1.0f)
        return;
    if (!((Palette *)p->colors))
        return;
    o->savedClut = ((Palette *)((Palette *)p->colors)->colors);
    ((Palette *)p->colors)->colors = (void *)((Palette *)o);
    Palette_Rotate(((Palette *)((Palette *)o->texture)->colors), o->row, o->start, o->count, o->backwards);
    ((Palette *)((Palette *)o->texture)->colors)->colors = (void *)((Palette *)o->savedClut);
}
