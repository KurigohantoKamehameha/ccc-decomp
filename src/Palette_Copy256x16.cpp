#include "game/palette.h"
#include "game/libc_funcs.h"
#include "game/palette_funcs.h"

int Palette_Copy256x16(Palette *h, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(h) != 2)
        return 0;
    memcpy(dst, h->colors, 0x200);
    return 1;
}
