#include "game/palette.h"

extern "C" int Palette_GetKind(Palette *);
extern "C" int Palette_Copy16x32(Palette *, void *);

extern "C" int Palette_CopyIf16x32(void *x, Palette *h)
{
    if (!h)
        return 0;
    if (Palette_GetKind(h) != 1)
        return 0;
    return Palette_Copy16x32(h, x);
}
