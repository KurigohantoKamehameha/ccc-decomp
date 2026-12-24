#include "game/funcs.h"
#include "game/design_data.h"

extern "C" void *CollisionData_NewSeenFlags(DesignData *designData)
{
    if (designData)
        return Mem_NewArray(designData->partCount * 4);
    return 0;
}
