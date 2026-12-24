#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {

FieldObj *FieldObj_FindByName(const char *name, int id)
{
    char **w;
    int i;
    FieldObjNode *n;
    FieldObj *o;

    i = 0;
    w = (char **)g_FieldObjLists;
    do {
        n = ((FieldObjNode *)(*w + 0x230))->next;
        if (n != (FieldObjNode *)(*w + 0x230)) {
            do {
                o = n->obj;
                n = n->next;
                if (strcmp(o->name, name) == 0 && o->id == id)
                    return o;
            } while (n != (FieldObjNode *)(*w + 0x230));
        }
        i++;
        w++;
    } while (i < 4);
    return 0;
}
}
