#include "game/design_data.h"
#include "game/design_parts.h"

extern "C" DesignMarker *DesignData_FindMarker(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if (!(designData->markers[i].flags & 0x40) && (short)(designData->markers[i].id & 0xFFFF) == id)
            return &designData->markers[i];
    }
    return 0;
}
