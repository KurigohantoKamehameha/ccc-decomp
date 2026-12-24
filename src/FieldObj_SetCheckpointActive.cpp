#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {

void FieldObj_SetCheckpointActive(int id, int on)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230);
        for (n = n->next; n != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230); n = n->next) {
            o = n->obj;
            if (strcmp(o->name, ((char *)D_089BDA78)) == 0) {
                if (on)
                    o->flags |= 0x20;
                else
                    o->flags &= ~0x20;
            }
        }
    }
}
}
