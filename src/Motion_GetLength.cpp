#include "game/motion_data.h"
#include "game/motion.h"

extern "C" float Motion_GetLength(Motion *r)
{
    if (!((MotionData *)r->data))
        return 0.0f;
    return ((MotionData *)r->data)->length;
}
