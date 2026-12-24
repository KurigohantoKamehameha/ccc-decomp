#include "game/palette.h"
#include "game/palette_funcs.h"

int Palette_CopyIf16x32(void *x, Palette *h)
{
    if (!h)
        return 0;
    if (Palette_GetKind(h) != 1)
        return 0;
    return Palette_Copy16x32(h, (int)x);
}
