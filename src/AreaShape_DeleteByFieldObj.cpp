#include "game/area_shape_funcs.h"

void AreaShape_DeleteByFieldObj(int arg0)
{
    int r0 = (int)AreaShape_FindByFieldObj((FieldObj *)arg0);
    AreaShape_Delete((AreaShape *)r0);
}
