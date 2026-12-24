#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" DesignModel *DesignData_GetModel(DesignData *designData, int i)
{
    if (i < designData->modelCount)
        return &designData->models[i];
    return 0;
}
