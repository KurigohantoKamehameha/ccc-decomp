#include "game/field_obj.h"
#include "game/model.h"

extern "C" {
extern int D_08A29648;
void FieldObj_SetModelColor(struct FieldObj *, int);

void FieldObj_StartDarken(FieldObj *fieldObj, int a)
{
    if (((struct Model **)fieldObj->vars) && *((struct Model **)fieldObj->vars)) {
        struct Model *q = *((struct Model **)fieldObj->vars);
        if (!a) {
            FieldObj_SetModelColor(fieldObj, D_08A29648);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = a;
        fieldObj->colorFrom = q->color;
        fieldObj->colorTo = D_08A29648;
    }
}
}
