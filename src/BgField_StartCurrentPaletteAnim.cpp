#include "game/funcs.h"
extern "C" int BgField_StartPaletteAnim(int, int, int, int, int, int, int, float);

extern "C" void BgField_StartCurrentPaletteAnim(int p0, int p1, int p2, int p3, int p4, int p5, float x0)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_StartPaletteAnim(r0, p0, p1, p2, p3, p4, p5, x0);
    return;
}
