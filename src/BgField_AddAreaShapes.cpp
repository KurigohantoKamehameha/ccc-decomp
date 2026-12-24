#include "game/bg_field.h"
#include "game/design_parts.h"
#include "game/area_shape_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"

extern "C" {
void BgField_AddAreaShapes(BgField *bgField)
{
    int n = DesignData_GetMarkerCount((DesignData *)bgField->design);
    int i;
    for (i = 0; i < n; i++) {
        DesignMarker *x = DesignData_GetMarker((DesignData *)bgField->design, i);
        if (x->flags & 0x840)
            continue;
        if ((short)(x->id & 0xFFFF) == -1)
            continue;
        AreaShape_Add(x);
    }
}
}
