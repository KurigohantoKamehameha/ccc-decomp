#include "game/funcs.h"
#include "game/protos.h"
#include "game/motion_set.h"

extern "C" void MotionSet_Delete(MotionSet *motionSet)
{
    if (motionSet) {
        if (motionSet->paks)
            Mem_FreeHeap3(motionSet->paks);
        Mem_Free(motionSet);
    }
}
