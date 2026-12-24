#include "game/motion_set.h"
#include "game/motion_set_funcs.h"

void MotionSet_SetPak(MotionSet *motionSet, int i, int v)
{
    ((int *)motionSet->paks)[i] = v;
}
