#include "game/motion.h"
#include "game/motion_funcs.h"

Motion *Motion_Ctor(Motion *motion)
{
    motion->data = 0;
    motion->id = -1;
    return motion;
}
