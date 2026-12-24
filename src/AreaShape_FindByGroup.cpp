#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
typedef struct Sub2 {
    char pad[0x28];
    int id;
} Sub2;

AreaShape *AreaShape_FindByGroup(int id)
{
    int i;
    AreaShape *s = 0;
    for (i = 0; i < 4; i++) {
        FieldObjNode *n = (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230);
        n = n->next;
        while (n != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230)) {
            FieldObj *o = n->obj;
            n = n->next;
            if (o->flags & 0x1000) {
                s = AreaShape_FindByFieldObj(o);
                if (s && (((Sub2 *)s->shape)->id >> 16) == id)
                    return s;
            }
        }
    }
    return 0;
}
}
