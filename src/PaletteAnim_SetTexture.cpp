#include "game/palette_anim.h"
#include "game/palette.h"
#include "game/texture.h"
#include "game/libc_funcs.h"
#include "game/palette_anim_funcs.h"

void PaletteAnim_SetTexture(PaletteAnim *paletteAnim, Texture *s)
{
    paletteAnim->texture = s;
    paletteAnim->originalPalette = ((Palette *)s->palette)->colors;
    if (((Palette *)s->palette)) {
        Palette *h = ((Palette *)s->palette);
        unsigned short n = h->count;
        if (h->format >= 3 && h->format < 4)
            memcpy(paletteAnim, h->colors, n << 2);
    }
}
