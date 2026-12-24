#include "game/area_shape.h"

extern "C" DListNode g_AreaShapeList;

extern "C" AreaShape *AreaShape_FindByActor(void *owner)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->owner == owner)
            return shape;
    }
    return 0;
}
