#include "game/field_obj.h"
#include "game/field_obj_list.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"
#include "game/vec_copy.h"

extern "C" {
void FieldObj_StartMove(FieldObj *, Pos3W, int);
}

extern "C" void FieldObj_MoveByName(const char *name, int id, Pos3W pos, int arg)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = &g_FieldObjLists[i]->head;
        for (node = node->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            fieldObj = node->obj;
            if (fieldObj && strcmp(fieldObj->name, name) == 0 && fieldObj->id == id) {
                FieldObj_StartMove(fieldObj, pos, arg);
                break;
            }
        }
    }
}
