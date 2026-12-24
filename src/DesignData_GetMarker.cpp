#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" DesignMarker *DesignData_GetMarker(DesignData *m, int i)
{
    if (i < m->markerCount)
        return &m->markers[i];
    return 0;
}
