#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern FieldObjList *g_FieldObjLists[];
extern char D_089BDAC4[];
extern char D_089BDAD0[];

int FieldObj_IsShinjiWallOrRoadblock(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *n;
        for (n = head->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            FieldObj *o = n->obj;
            if (id == o->id) {
                if (strstr(o->name, D_089BDAC4) || strstr(o->name, D_089BDAD0))
                    return 1;
            }
        }
    }
    return 0;
}
}
