#include "game/trail.h"

extern "C" int Trail_IsDone(Trail *p0)
{
    return ((unsigned int)(p0->flags & 0x2) >> 1);
}
