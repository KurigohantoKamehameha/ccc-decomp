#include "game/trail.h"

extern "C" void Trail_MarkDirty(Trail *p0)
{
    p0->flags = (p0->flags | 0x1);
}
