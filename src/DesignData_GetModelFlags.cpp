#include "game/design_parts.h"
#include "game/design_data.h"
#include "game/design_data_funcs.h"

int DesignData_GetModelFlags(DesignData *designData, int i)
{
    if (i < designData->modelCount)
        return designData->models[i].flags;
    return 0;
}
