#include "game/design_data.h"
#include "game/design_parts.h"

extern "C" DesignMarker *DesignData_FindMarkerByData(DesignData *m, int id)
{
    int i;
    for (i = 0; i < m->markerCount; i++) {
        if (!(m->markers[i].flags & 0x40) && (m->markers[i].id >> 16) == id)
            return &m->markers[i];
    }
    return 0;
}
