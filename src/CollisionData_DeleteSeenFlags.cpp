#include "game/collision_data_funcs.h"
#include "game/mem_funcs.h"

void CollisionData_DeleteSeenFlags(void *p)
{
    if (p)
        Mem_FreeHeap3(p);
}
