#include "game/collision_data_funcs.h"
#include "game/file_funcs.h"

void CollisionData_Free(void *p)
{
    if (p)
        File_Free(p);
}
