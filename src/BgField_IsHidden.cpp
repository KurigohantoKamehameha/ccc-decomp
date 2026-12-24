#include "game/bg_field.h"

extern "C" int BgField_IsHidden(BgField *p0)
{
    return ((p0->flags & 0x2) != 0);
}
