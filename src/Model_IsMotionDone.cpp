#include "game/model.h"

extern "C" float Motion_GetLength(void *);

extern "C" bool Model_IsMotionDone(Model *o)
{
    if (o->motion == 0)
        return 1;
    if (o->loop)
        return 1;
    return !(o->frame < Motion_GetLength(o->motion));
}
