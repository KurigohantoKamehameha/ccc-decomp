#include "game/palette.h"

extern "C" int Palette_GetKind(Palette *);
extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" int Palette_Copy256x32(Palette *h, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(h) != 3)
        return 0;
    memcpy(dst, h->colors, 0x400);
    return 1;
}
