#include "game/field_obj.h"
#include "game/model.h"
#include "game/field_obj_funcs.h"

extern "C" {
void FieldObj_UpdateFade(FieldObj *fieldObj)
{
    float lo, step, v;
    struct Model *x;
    if (fieldObj->fadeFrames <= 0 || fieldObj->fadeFrame >= fieldObj->fadeFrames)
        return;
    lo = fieldObj->alphaFrom;
    step = (fieldObj->alphaTo - lo) / (float)fieldObj->fadeFrames;
    fieldObj->fadeFrame++;
    fieldObj->alpha = lo + step * (float)fieldObj->fadeFrame;
    if (!((struct Model **)fieldObj->vars))
        return;
    x = *((struct Model **)fieldObj->vars);
    if (!x)
        return;
    v = fieldObj->alpha * 255.0f;
    x->flags |= 0x40;
    x->alpha = (int)v;
}
}
