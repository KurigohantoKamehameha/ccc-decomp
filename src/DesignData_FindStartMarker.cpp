#include "game/design_data.h"
#include "game/design_parts.h"

extern "C" DesignMarker *DesignData_FindStartMarker(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if ((designData->markers[i].flags & 0x40) && designData->markers[i].id == id)
            return &designData->markers[i];
    }
    return 0;
}
