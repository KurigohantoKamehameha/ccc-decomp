#include "game/field_obj.h"
#include "game/field_obj_list.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
#define HEAD(l) ((struct FieldObjNode *)(*(l) + 0x230))

int FieldObj_CountByFlags(int m1, int m2)
{
    int n = 0;
    int i = 0;
    int *l = (int *)g_FieldObjLists;
    do {
        struct FieldObjNode *h = HEAD(l);
        struct FieldObjNode *p = h->next;
        if (p != h) {
            do {
                int f = p->obj->flags;
                if ((f & m1) && !(f & m2))
                    n++;
                p = p->next;
            } while (p != h);
        }
        i++;
        l++;
    } while (i < 4);
    return n;
}
}
