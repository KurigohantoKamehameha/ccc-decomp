#include "game/tex_ref.h"
#include "game/palette.h"
#include "game/tex_ref_funcs.h"

struct R {
    int pad[3];
    Palette *palette;
};

int TexRef_GetClutBlocks(TexRef *texRef)
{
    Palette *h;
    int n;
    if (!(texRef->flags & 4))
        return 0;
    h = ((R *)texRef->texture)->palette;
    n = h->count / 16;
    if (h->format == 3)
        n *= 2;
    if (n > 32)
        n = 32;
    return n;
}
