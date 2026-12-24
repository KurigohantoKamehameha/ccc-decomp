#include "game/funcs.h"
#include "game/protos.h"
#include "game/motion_set.h"

extern "C" void MotionSet_Delete(MotionSet *o)
{
    if (o) {
        if (o->paks)
            Mem_FreeHeap3(o->paks);
        Mem_Free(o);
    }
}
