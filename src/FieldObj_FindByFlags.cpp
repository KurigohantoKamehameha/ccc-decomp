#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"

extern "C" {
extern FieldObjList *g_FieldObjLists[4];

FieldObj *FieldObj_FindByFlags(unsigned int mask, int id)
{
    int i;
    for (i = 0; i < 4; ++i) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *n = head->next;
        while (n != head) {
            FieldObj *obj = n->obj;
            n = n->next;
            if ((obj->flags & mask) != 0 && obj->id == id)
                return obj;
        }
    }
    return 0;
}
}
