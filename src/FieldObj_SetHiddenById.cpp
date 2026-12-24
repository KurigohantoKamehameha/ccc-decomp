#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/vec.h"
#include "game/field_obj_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern FieldObjList *g_FieldObjLists[];

void FieldObj_SetHiddenById(int id, int on)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && id == o->id) {
                if (on)
                    o->drawFlags |= 1;
                else
                    o->drawFlags &= ~1;
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
