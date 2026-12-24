#include "game/palette_anim.h"
#include "game/palette.h"
#include "game/texture.h"
extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" void PaletteAnim_SetTexture(PaletteAnim *o, Texture *s)
{
    o->texture = s;
    o->originalPalette = ((Palette *)s->palette)->colors;
    if (((Palette *)s->palette)) {
        Palette *h = ((Palette *)s->palette);
        unsigned short n = h->count;
        if (h->format >= 3 && h->format < 4)
            memcpy(o, h->colors, n << 2);
    }
}
