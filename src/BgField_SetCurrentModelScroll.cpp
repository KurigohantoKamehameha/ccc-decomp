#include "game/bg_field_funcs.h"

void BgField_SetCurrentModelScroll(int p0, float x0)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelScroll(x0, r0, p0);
    return;
}
