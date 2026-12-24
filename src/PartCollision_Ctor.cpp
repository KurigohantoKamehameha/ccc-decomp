#include "game/part_collision.h"

extern "C" PartCollision *PartCollision_Ctor(PartCollision *p0)
{
    p0->owner = 0;
    p0->data = 0;
    p0->collision = 0;
    return p0;
}
