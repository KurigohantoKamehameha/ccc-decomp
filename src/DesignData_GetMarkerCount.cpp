#include "game/design_data.h"

extern "C" int DesignData_GetMarkerCount(DesignData *designData)
{
    if (designData)
        return designData->markerCount;
    return 0;
}
