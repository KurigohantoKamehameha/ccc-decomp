#include "game/funcs.h"
extern "C" int BgField_SetModelFlags(int, int, int);

extern "C" void BgField_SetCurrentModelFlags(int p0, int p1)
{
    if (p0 < 0) {
        return;
    }
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelFlags(r0, p0, p1);
    return;
}
