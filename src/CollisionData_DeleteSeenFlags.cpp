#include "game/funcs.h"
#include "game/protos.h"

extern "C" void CollisionData_DeleteSeenFlags(void *p)
{
    if (p)
        Mem_FreeHeap3(p);
}
