#include "game/palette.h"
#include "game/libc_funcs.h"
#include "game/palette_funcs.h"

int Palette_Copy16x16(Palette *h, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(h) != 0)
        return 0;
    memcpy(dst, h->colors, 0x20);
    return 1;
}
