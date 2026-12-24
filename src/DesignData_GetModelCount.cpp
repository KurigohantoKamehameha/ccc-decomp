#include "game/design_data.h"

extern "C" int DesignData_GetModelCount(DesignData *designData)
{
    if (designData)
        return designData->modelCount;
    return 0;
}
