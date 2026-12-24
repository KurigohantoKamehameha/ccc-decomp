#include "game/funcs.h"
extern "C" int BgField_StartPaletteFade(int, int, int, int);

extern "C" void BgField_StartCurrentPaletteFade(int p0, int p1, int p2)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_StartPaletteFade(r0, p0, p1, p2);
    return;
}
