#include "game/trail.h"
#include "game/trail_funcs.h"

int Trail_IsDone(Trail *p0)
{
    return ((unsigned int)(p0->flags & 0x2) >> 1);
}
