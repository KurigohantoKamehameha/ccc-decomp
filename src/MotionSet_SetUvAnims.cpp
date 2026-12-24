#include "game/motion_set.h"
#include "game/motion_set_funcs.h"

void MotionSet_SetUvAnims(MotionSet *motionSet, int v)
{
    motionSet->uvAnims = (void *)(v);
}
