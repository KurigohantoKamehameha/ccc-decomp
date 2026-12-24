#include "game/model.h"

extern "C" {
void Model_UpdateMotion(struct Model *);
float UvAnimData_GetLength(void *);
float ColorAnim_GetLength(void *);
void Model_UpdateMaterialAnim(struct Model *);

void Model_UpdateAnims(struct Model *o)
{
    if (!o->motionPaused)
        Model_UpdateMotion(o);
    if (o->uvAnim && !o->uvPaused) {
        o->uvTime += o->uvSpeed * o->uvSpeedScale;
        if (UvAnimData_GetLength(o->uvAnim) < o->uvTime)
            o->uvTime = 0.0f;
    }
    if (o->colorAnim && !o->colorPaused) {
        o->colorTime += o->colorSpeed * o->colorSpeedScale;
        if (ColorAnim_GetLength(o->colorAnim) < o->colorTime)
            o->colorTime = 0.0f;
    }
    Model_UpdateMaterialAnim(o);
}
}
