#include "game/funcs.h"
extern "C" int BgField_SetModelScroll(int, int, float);

extern "C" void BgField_SetCurrentModelScroll(int p0, float x0)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelScroll(r0, p0, x0);
    return;
}
