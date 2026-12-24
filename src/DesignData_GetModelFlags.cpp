#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" int DesignData_GetModelFlags(DesignData *designData, int i)
{
    if (i < designData->modelCount)
        return designData->models[i].flags;
    return 0;
}
