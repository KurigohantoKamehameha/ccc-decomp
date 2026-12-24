#include "game/field_obj.h"
#include "game/model.h"
#include "game/field_obj_funcs.h"

extern "C" {
void FieldObj_StartRestoreColor(FieldObj *fieldObj, int a)
{
    if (((struct Model **)fieldObj->vars) && *((struct Model **)fieldObj->vars)) {
        struct Model *q = *((struct Model **)fieldObj->vars);
        if (!a) {
            FieldObj_SetModelColor(fieldObj, fieldObj->originalColor);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = a;
        fieldObj->colorFrom = q->color;
        fieldObj->colorTo = fieldObj->originalColor;
    }
}
}
