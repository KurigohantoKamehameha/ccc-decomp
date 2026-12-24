#include "game/area_shape_funcs.h"

void AreaShape_DeleteById(int arg0)
{
    int r0 = (int)AreaShape_FindById(arg0);
    AreaShape_DeleteWithObj((AreaShape *)r0);
}
