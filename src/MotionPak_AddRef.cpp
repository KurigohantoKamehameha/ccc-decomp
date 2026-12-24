#include "game/motion_pak.h"

extern "C" MotionPak *MotionPak_AddRef(MotionPak *motionPak)
{
    if (motionPak)
        motionPak->refCount++;
    return motionPak;
}
