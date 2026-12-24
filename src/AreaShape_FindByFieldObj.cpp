#include "game/area_shape.h"
#include "game/area_shape_funcs.h"

extern "C" DListNode g_AreaShapeList;

AreaShape *AreaShape_FindByFieldObj(FieldObj *fieldObj)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->fieldObj == fieldObj)
            return shape;
    }
    return 0;
}
