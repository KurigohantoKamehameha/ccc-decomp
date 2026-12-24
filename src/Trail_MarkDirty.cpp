#include "game/trail.h"
#include "game/trail_funcs.h"

void Trail_MarkDirty(Trail *p0)
{
    p0->flags = (p0->flags | 0x1);
}
