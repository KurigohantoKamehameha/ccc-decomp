#include "game/palette.h"

extern "C" int Palette_GetKind(Palette *);
extern "C" int memcpy(int, int, int);

extern "C" unsigned char Palette_Copy16x32(Palette *p0, int p1)
{
    if (p1 == 0) {
        return 0;
    }
    int r0 = Palette_GetKind(p0);
    if (r0 != 0x1) {
        return 0;
    }
    memcpy(p1, ((int)p0->colors), 0x40);
    return 0x1;
}
