#include "game/design_parts.h"
#include "game/design_data.h"
#include "game/design_data_funcs.h"

DesignModel *DesignData_GetModel(DesignData *designData, int i)
{
    if (i < designData->modelCount)
        return &designData->models[i];
    return 0;
}
