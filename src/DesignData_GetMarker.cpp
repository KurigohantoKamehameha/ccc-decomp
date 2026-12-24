#include "game/design_parts.h"
#include "game/design_data.h"
#include "game/design_data_funcs.h"

DesignMarker *DesignData_GetMarker(DesignData *designData, int i)
{
    if (i < designData->markerCount)
        return &designData->markers[i];
    return 0;
}
