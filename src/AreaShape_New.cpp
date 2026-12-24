#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"

AreaShape *AreaShape_New(void *shape)
{
    AreaShape *r = (AreaShape *)Mem_New(sizeof(AreaShape));
    DList_Init(&r->node);
    r->node.data = r;
    r->flags = 0;
    r->shape = shape;
    r->fieldObj = 0;
    r->owner = 0;
    return r;
}
