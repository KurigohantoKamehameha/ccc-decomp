#include "game/field_obj.h"

struct FU {
    unsigned f;
    char pad[0x1DC];
    int v;
};

struct FT {
    struct FU *u;
};

extern "C" void FieldObj_SetModelColor(FieldObj *fieldObj, int v)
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
