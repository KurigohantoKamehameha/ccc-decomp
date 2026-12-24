#include "game/field_obj.h"

extern "C" {
typedef struct S {
    int type;
    float r;
} S;

int Sphere_Overlaps(float *, float *, float, float);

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
        if (Sphere_Overlaps(((float *)&fieldObj->position), ((float *)&fieldObj2->position), s->r, t->r))
            return 1;
        break;
    case 3:
        break;
    }
    return 0;
}
}
