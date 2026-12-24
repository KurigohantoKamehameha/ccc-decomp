#include "game/bone_model.h"
#include "game/effect_bone_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void EffectBone_GetTranslation(Mat4 *out, BoneModel *model)
{
    BoneTransform transform;
    Vec4 position;
    Mat4 original;

    EffectBone_GetMatrix(&original, model);
    transform.matrix = original;
    position = transform.parts.position;
    Vfpu_Mat4Identity(&transform.matrix);
    transform.parts.position = position;
    *out = transform.matrix;
}
}
