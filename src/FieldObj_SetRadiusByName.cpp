#include "game/field_obj.h"
#include "game/field_obj_list.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
#define HEAD(l) ((struct FieldObjNode *)(*(l) + 0x230))

void FieldObj_SetRadiusByName(const char *name, float v)
{
    int i = 0;
    int *l = (int *)g_FieldObjLists;
    do {
        struct FieldObjNode *h = HEAD(l);
        struct FieldObjNode *p = h->next;
        if (p != h) {
            do {
                struct FieldObj *o = p->obj;
                p = p->next;
                if (strcmp(o->name, name) == 0)
                    o->radius = v;
            } while (p != HEAD(l));
        }
        i++;
        l++;
    } while (i < 4);
}
}
