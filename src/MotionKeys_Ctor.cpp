#include "game/motion.h"
#include "game/motion_keys_funcs.h"

MotionKeys *MotionKeys_Ctor(MotionKeys *motionKeys)
{
    motionKeys->keys = 0;
    motionKeys->count = 0;
    return motionKeys;
}
