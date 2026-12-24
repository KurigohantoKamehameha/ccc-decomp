#include "game/design_data.h"
#include "game/design_data_funcs.h"

int DesignData_GetModelCount(DesignData *designData)
{
    if (designData)
        return designData->modelCount;
    return 0;
}
