#include "game/funcs.h"

extern "C" void CollisionData_Free(void *p)
{
    if (p)
        File_Free((int)(p));
}
