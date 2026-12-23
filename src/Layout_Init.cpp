#include "game/layout_funcs.h"

Layout *Layout_Init(Layout *l)
{
    l->mob = 0;
    l->flags = 0;
    l->motion = -1;
    l->resourceId = -1;
    l->packId = -1;
    l->imageBank = -1;
    l->motionFrames = 0;
    l->parts = 0;
    l->binds = 0;
    l->partCount = 0;
    l->step = 0;
    l->f2C = -1;
    l->fade = 0.0f;
    l->fadeStep = 0.0f;
    l->pos.x = 0.0f;
    l->pos.y = 0.0f;
    l->shared = 1;
    return l;
}
