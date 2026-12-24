#include "game/motion_pak.h"
#include "game/motion_pak_funcs.h"

MotionPak *MotionPak_AddRef(MotionPak *motionPak)
{
    if (motionPak)
        motionPak->refCount++;
    return motionPak;
}
