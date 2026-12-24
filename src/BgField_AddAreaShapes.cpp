#include "game/bg_field.h"
#include "game/design_parts.h"

extern "C" {
int DesignData_GetMarkerCount(void *);
DesignMarker *DesignData_GetMarker(void *, int);
void AreaShape_Add(DesignMarker *);

void BgField_AddAreaShapes(BgField *o)
{
    int n = DesignData_GetMarkerCount(o->design);
    int i;
    for (i = 0; i < n; i++) {
        DesignMarker *x = DesignData_GetMarker(o->design, i);
        if (x->flags & 0x840)
            continue;
        if ((short)(x->id & 0xFFFF) == -1)
            continue;
        AreaShape_Add(x);
    }
}
}
