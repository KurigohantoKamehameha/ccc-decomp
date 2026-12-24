#include "game/design_data.h"
#include "game/design_parts.h"

extern "C" DesignMarker *DesignData_FindMarker(DesignData *m, int id)
{
    int i;
    for (i = 0; i < m->markerCount; i++) {
        if (!(m->markers[i].flags & 0x40) && (short)(m->markers[i].id & 0xFFFF) == id)
            return &m->markers[i];
    }
    return 0;
}
