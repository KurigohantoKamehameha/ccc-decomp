#include "game/bg_field_funcs.h"

void BgField_SetCurrentModelFrame(int p0, int p1)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelFrame((BgField *)r0, p0, p1);
    return;
}
