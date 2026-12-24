#include "game/field_obj_list.h"
#include "game/field_obj.h"
struct Pos3W;

extern "C" {
extern char *g_FieldObjLists[1];
int Collision_RayCast(void *, int, int, int, int, int, int);

int FieldObj_RayCast(Pos3W *a, Pos3W *b, Pos3W *c, Pos3W *d)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(g_FieldObjLists[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (o && !(o->flags & 0x10008) && o->collisionData && o->collision &&
                Collision_RayCast(o->collision, (int)a, (int)b, 4, (int)c, (int)d, 0))
                return 1;
        }
    }
    return 0;
}
}
