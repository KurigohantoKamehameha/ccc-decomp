#include "game/palette.h"

extern "C" int Palette_GetKind(Palette *);
extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" int Palette_Copy16x16(Palette *h, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(h) != 0)
        return 0;
    memcpy(dst, h->colors, 0x20);
    return 1;
}
