#include "game/field_obj.h"
#include "game/field_obj_funcs.h"

struct FU {
    unsigned f;
    char pad[0x1DC];
    int v;
};

struct FT {
    struct FU *u;
};

void FieldObj_SetModelColor(FieldObj *fieldObj, int v)
{
    struct FT *t = ((struct FT *)fieldObj->vars);
    if (t) {
        struct FU *u = t->u;
        if (u) {
            u->v = v;
            u->f |= 0x80;
        }
    }
}
