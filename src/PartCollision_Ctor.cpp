#include "game/part_collision.h"

extern "C" PartCollision *PartCollision_Ctor(PartCollision *partCollision)
{
    partCollision->owner = 0;
    partCollision->data = 0;
    partCollision->collision = 0;
    return partCollision;
}
