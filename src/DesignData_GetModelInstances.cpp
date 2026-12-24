#include "game/design_parts.h"
#include "game/design_data.h"
#include "game/design_data_funcs.h"

int DesignData_GetModelInstances(DesignData *designData, int i)
{
    if (i < designData->modelCount)
        return designData->models[i].instances;
    return 0;
}
