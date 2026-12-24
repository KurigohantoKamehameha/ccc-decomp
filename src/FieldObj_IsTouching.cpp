#include "game/field_obj.h"

extern "C" {
typedef struct S {
    int type;
    float r;
} S;

int Sphere_Overlaps(float *, float *, float, float);

int FieldObj_IsTouching(FieldObj *a, FieldObj *b)
{
    S *s = ((S *)a->shape);
    S *t;
    if (s == 0)
        return 0;
    t = ((S *)b->shape);
    if (t == 0)
        return 0;
    switch (s->type) {
    case 0:
    case 1:
        break;
    case 2:
        if (Sphere_Overlaps(((float *)&a->position), ((float *)&b->position), s->r, t->r))
            return 1;
        break;
    case 3:
        break;
    }
    return 0;
}
}
