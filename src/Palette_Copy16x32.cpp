#include "game/palette.h"
#include "game/libc_funcs.h"
#include "game/palette_funcs.h"

unsigned char Palette_Copy16x32(Palette *p0, int p1)
{
    if (p1 == 0) {
        return 0;
    }
    int r0 = Palette_GetKind(p0);
    if (r0 != 0x1) {
        return 0;
    }
    memcpy((void *)p1, p0->colors, 0x40);
    return 0x1;
}
