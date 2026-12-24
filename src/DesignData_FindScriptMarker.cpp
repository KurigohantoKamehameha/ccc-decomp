#include "game/design_data.h"
#include "game/design_parts.h"

extern "C" DesignMarker *DesignData_FindScriptMarker(DesignData *m, int id)
{
    int i;
    for (i = 0; i < m->markerCount; i++) {
        if (m->markers[i].script != -1 && !(m->markers[i].flags & 0x40) && id == (short)(m->markers[i].script & 0xFFFF))
            return &m->markers[i];
    }
    return 0;
}
