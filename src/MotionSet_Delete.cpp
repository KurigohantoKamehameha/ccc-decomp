#include "game/motion_set.h"
#include "game/mem_funcs.h"
#include "game/motion_set_funcs.h"

void MotionSet_Delete(MotionSet *motionSet)
{
    if (motionSet) {
        if (motionSet->paks)
            Mem_FreeHeap3(motionSet->paks);
        Mem_Free(motionSet);
    }
}
