#include "game/motion_set.h"

extern "C" void MotionSet_SetPak(MotionSet *motionSet, int i, int v)
{
    ((int *)motionSet->paks)[i] = v;
}
