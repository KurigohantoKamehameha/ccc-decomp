#include "game/design_data.h"
#include "game/collision_data_funcs.h"
#include "game/mem_funcs.h"

void *CollisionData_NewSeenFlags(DesignData *designData)
{
    if (designData)
        return Mem_NewArray(designData->partCount * 4);
    return 0;
}
