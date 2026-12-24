#include "game/model.h"
#include "game/color_anim_funcs.h"
#include "game/model_funcs.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
void Model_UpdateAnims(Model *o)
{
    if (!o->motionPaused)
        Model_UpdateMotion(o);
    if (o->uvAnim && !o->uvPaused) {
        o->uvTime += o->uvSpeed * o->uvSpeedScale;
        if (UvAnimData_GetLength((UvAnimData *)o->uvAnim) < o->uvTime)
            o->uvTime = 0.0f;
    }
    if (o->colorAnim && !o->colorPaused) {
        o->colorTime += o->colorSpeed * o->colorSpeedScale;
        if (ColorAnim_GetLength((ColorAnim *)o->colorAnim) < o->colorTime)
            o->colorTime = 0.0f;
    }
    Model_UpdateMaterialAnim(o);
}
}
