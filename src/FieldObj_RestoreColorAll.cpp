#include "game/field_obj_list.h"
#include "game/vec.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

extern FieldObjList *g_FieldObjLists[];
extern const char D_089BDA84[1];

void FieldObj_RestoreColorAll(void)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && strcmp(o->name, D_089BDA84) != 0)
                FieldObj_StartRestoreColor(o, 0);
        }
    }
}
#ifdef __cplusplus
}
#endif
