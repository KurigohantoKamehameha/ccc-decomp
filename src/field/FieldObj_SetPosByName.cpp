#include "game/field_obj.h"
#include "game/field_obj_list.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"
#include "game/vec_copy.h"

extern "C" {
void FieldObj_SetPos(FieldObj *, Pos3W);
}

extern "C" void FieldObj_SetPosByName(const char *name, int id, Pos3W pos)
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
