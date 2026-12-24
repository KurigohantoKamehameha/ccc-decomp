#include "game/funcs.h"
extern "C" int BgField_SetModelFrame(int, int, int);

extern "C" void BgField_SetCurrentModelFrame(int p0, int p1)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelFrame(r0, p0, p1);
    return;
}
