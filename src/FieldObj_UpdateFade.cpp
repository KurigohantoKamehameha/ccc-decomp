#include "game/field_obj.h"
#include "game/model.h"

extern "C" {
void FieldObj_UpdateFade(struct FieldObj *o)
{
    float lo, step, v;
    struct Model *x;
    if (o->fadeFrames <= 0 || o->fadeFrame >= o->fadeFrames)
        return;
    lo = o->alphaFrom;
    step = (o->alphaTo - lo) / (float)o->fadeFrames;
    o->fadeFrame++;
    o->alpha = lo + step * (float)o->fadeFrame;
    if (!((struct Model **)o->vars))
        return;
    x = *((struct Model **)o->vars);
    if (!x)
        return;
    v = o->alpha * 255.0f;
    x->flags |= 0x40;
    x->alpha = (int)v;
}
}
