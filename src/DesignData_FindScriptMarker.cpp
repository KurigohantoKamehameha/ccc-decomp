#include "game/design_data.h"
#include "game/design_parts.h"

extern "C" DesignMarker *DesignData_FindScriptMarker(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if (designData->markers[i].script != -1 && !(designData->markers[i].flags & 0x40) && id == (short)(designData->markers[i].script & 0xFFFF))
            return &designData->markers[i];
    }
    return 0;
}
