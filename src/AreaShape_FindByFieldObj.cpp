#include "game/area_shape.h"

extern "C" DListNode g_AreaShapeList;

extern "C" AreaShape *AreaShape_FindByFieldObj(FieldObj *fieldObj)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->fieldObj == fieldObj)
            return shape;
    }
    return 0;
}
