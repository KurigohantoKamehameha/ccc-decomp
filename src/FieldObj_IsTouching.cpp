#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/sphere_funcs.h"

extern "C" {
typedef struct S {
    int type;
    float r;
} S;

int FieldObj_IsTouching(FieldObj *fieldObj, FieldObj *fieldObj2)
{
    S *s = ((S *)fieldObj->shape);
    S *t;
    if (s == 0)
        return 0;
    t = ((S *)fieldObj2->shape);
    if (t == 0)
        return 0;
    switch (s->type) {
    case 0:
    case 1:
        break;
    case 2:
        if (Sphere_Overlaps((const Vec3Copy *)((float *)&fieldObj->position), (const Vec3Copy *)((float *)&fieldObj2->position), s->r, t->r))
            return 1;
        break;
    case 3:
        break;
    }
    return 0;
}
}
