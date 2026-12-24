#include "game/motion_set.h"

extern "C" void MotionSet_SetUvAnims(MotionSet *motionSet, int v)
{
    motionSet->uvAnims = (void *)(v);
}
