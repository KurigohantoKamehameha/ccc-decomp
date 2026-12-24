#include "game/model.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"

bool Model_IsMotionDone(Model *o)
{
    if (o->motion == 0)
        return 1;
    if (o->loop)
        return 1;
    return !(o->frame < Motion_GetLength((Motion *)o->motion));
}
