#include "game/motion.h"

extern "C" MotionKeys *MotionKeys_Ctor(MotionKeys *motionKeys)
{
    motionKeys->keys = 0;
    motionKeys->count = 0;
    return motionKeys;
}
