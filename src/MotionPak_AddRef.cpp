#include "game/motion_pak.h"

extern "C" MotionPak *MotionPak_AddRef(MotionPak *o)
{
    if (o)
        o->refCount++;
    return o;
}
