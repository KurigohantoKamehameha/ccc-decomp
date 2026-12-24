#include "game/design_data.h"
#include "game/design_data_funcs.h"

int DesignData_GetMarkerCount(DesignData *designData)
{
    if (designData)
        return designData->markerCount;
    return 0;
}
