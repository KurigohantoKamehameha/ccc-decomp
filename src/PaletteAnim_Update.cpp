#include "game/palette.h"
#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"

extern "C" void Palette_Rotate(Palette *, int, int, int, int);

void PaletteAnim_Update(PaletteAnim *paletteAnim)
{
    Palette *p = ((Palette *)paletteAnim->texture);
    if (!p)
        return;
    if (paletteAnim->time >= 1.0f)
        paletteAnim->time -= 1.0f;
    paletteAnim->time += paletteAnim->speed;
    if (paletteAnim->time < 1.0f)
        return;
    if (!((Palette *)p->colors))
        return;
    paletteAnim->savedClut = ((Palette *)((Palette *)p->colors)->colors);
    ((Palette *)p->colors)->colors = (void *)((Palette *)paletteAnim);
    Palette_Rotate(((Palette *)((Palette *)paletteAnim->texture)->colors), paletteAnim->row, paletteAnim->start, paletteAnim->count, paletteAnim->backwards);
    ((Palette *)((Palette *)paletteAnim->texture)->colors)->colors = (void *)((Palette *)paletteAnim->savedClut);
}
