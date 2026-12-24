#include "game/bg_field.h"

extern "C" void BgField_SetTrapsEnabled(BgField *bgField, int p1)
{
    if (!((p1 & 0xFF) == 0)) {
        bgField->flags = (bgField->flags | 0x4);
        return;
    }
    bgField->flags = (bgField->flags & -5);
    return;
}
