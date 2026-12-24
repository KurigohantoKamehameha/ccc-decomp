#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char *g_FieldObjLists[1];
extern char D_089BDABC[1];

int FieldObj_IsReliefId(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(g_FieldObjLists[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (id == o->id && strstr(o->name, D_089BDABC))
                return 1;
        }
    }
    return 0;
}
}
