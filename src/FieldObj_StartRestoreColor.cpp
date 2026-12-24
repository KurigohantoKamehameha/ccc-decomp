#include "game/field_obj.h"
#include "game/model.h"

extern "C" {
void FieldObj_SetModelColor(struct FieldObj *, int);

void FieldObj_StartRestoreColor(struct FieldObj *o, int a)
{
    if (((struct Model **)o->vars) && *((struct Model **)o->vars)) {
        struct Model *q = *((struct Model **)o->vars);
        if (!a) {
            FieldObj_SetModelColor(o, o->originalColor);
            return;
        }
        o->colorTime = 0;
        o->colorDuration = a;
        o->colorFrom = q->color;
        o->colorTo = o->originalColor;
    }
}
}
