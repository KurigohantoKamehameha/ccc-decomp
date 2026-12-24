#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/collision_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {

int FieldObj_RayCast(Pos3W *a, Pos3W *b, Pos3W *c, Pos3W *d)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (o && !(o->flags & 0x10008) && o->collisionData && o->collision &&
                Collision_RayCast((Collision *)o->collision, (Vec3WA *)a, (Vec3WA *)b, 4, (Vec4A *)c, (Vec3WA *)d, 0))
                return 1;
        }
    }
    return 0;
}
}
