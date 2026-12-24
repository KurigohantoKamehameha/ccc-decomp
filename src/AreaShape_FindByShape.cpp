#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"

AreaShape *AreaShape_FindByShape(void *data)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->shape == data)
            return shape;
    }
    return 0;
}
