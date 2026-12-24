#include "game/bg_field.h"

extern "C" void BgField_SetTrapsEnabled(BgField *p0, int p1)
{
    if (!((p1 & 0xFF) == 0)) {
        p0->flags = (p0->flags | 0x4);
        return;
    }
    p0->flags = (p0->flags & -5);
    return;
}
