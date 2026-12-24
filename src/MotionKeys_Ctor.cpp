#include "game/motion.h"

extern "C" MotionKeys *MotionKeys_Ctor(MotionKeys *f)
{
    f->keys = 0;
    f->count = 0;
    return f;
}
