#include "game/motion_set.h"

extern "C" void MotionSet_SetUvAnims(MotionSet *o, int v)
{
    o->uvAnims = (void *)(v);
}
