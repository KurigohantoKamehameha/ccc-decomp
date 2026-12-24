#include "game/layout_funcs.h"

Layout *Layout_Init(Layout *layout)
{
    layout->mob = 0;
    layout->flags = 0;
    layout->motion = -1;
    layout->resourceId = -1;
    layout->packId = -1;
    layout->imageBank = -1;
    layout->motionFrames = 0;
    layout->parts = 0;
    layout->binds = 0;
    layout->partCount = 0;
    layout->step = 0;
    layout->f2C = -1;
    layout->fade = 0.0f;
    layout->fadeStep = 0.0f;
    layout->pos.x = 0.0f;
    layout->pos.y = 0.0f;
    layout->shared = 1;
    return layout;
}
