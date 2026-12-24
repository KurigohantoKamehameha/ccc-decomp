#include "game/motion_set.h"

extern "C" void MotionSet_SetPak(MotionSet *o, int i, int v)
{
    ((int *)o->paks)[i] = v;
}
