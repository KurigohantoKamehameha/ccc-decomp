#include "game/field_obj.h"
#include "game/model.h"

extern "C" {
extern int D_08A29648;
void FieldObj_SetModelColor(struct FieldObj *, int);

void FieldObj_StartDarken(struct FieldObj *o, int a)
{
    if (((struct Model **)o->vars) && *((struct Model **)o->vars)) {
        struct Model *q = *((struct Model **)o->vars);
        if (!a) {
            FieldObj_SetModelColor(o, D_08A29648);
            return;
        }
        o->colorTime = 0;
        o->colorDuration = a;
        o->colorFrom = q->color;
        o->colorTo = D_08A29648;
    }
}
}
