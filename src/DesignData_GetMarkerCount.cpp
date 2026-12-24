#include "game/design_data.h"

extern "C" int DesignData_GetMarkerCount(DesignData *m)
{
    if (m)
        return m->markerCount;
    return 0;
}
