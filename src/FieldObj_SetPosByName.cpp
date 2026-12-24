#include "game/field_obj.h"
#include "game/field_obj_list.h"

struct __attribute__((aligned(16))) LocalVec3 {
    float x, y, z;

    LocalVec3() {}

    LocalVec3(const LocalVec3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

extern "C" {
extern FieldObjList *g_FieldObjLists[];
int strcmp(const char *, const char *);
void FieldObj_SetPos(FieldObj *, LocalVec3);
}

extern "C" void FieldObj_SetPosByName(const char *name, int id, LocalVec3 pos)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && strcmp(o->name, name) == 0 && o->id == id) {
                FieldObj_SetPos(o, pos);
                break;
            }
        }
    }
}
