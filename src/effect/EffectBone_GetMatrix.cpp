#include "game/types.h"
#include "game/effect_bone_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct BoneModel {
    char pad[0xEC];
    int bone;
    char *skel;
} BoneModel;

void EffectBone_GetMatrix(Mat4 *out, BoneModel *model)
{
    Mat4 matrix;
    Vfpu_Mat4Identity(&matrix);
    if (model) {
        Mat4 normalized;
        Model_GetWorldMatrixById((Model *)(model->skel + 0x3F0), model->bone, &matrix);
        Mat4_Set((Mat4A *)normalized.m, matrix.m[0], matrix.m[1], matrix.m[2], matrix.m[3], matrix.m[4], matrix.m[5],
            matrix.m[6], matrix.m[7], matrix.m[8], matrix.m[9], matrix.m[10], matrix.m[11], matrix.m[12], matrix.m[13],
            matrix.m[14], matrix.m[15]);
        Mat4_NormalizeAxes(&normalized);
        {
            Mat4 *result = &normalized;
            matrix = *result;
        }
    }
    *out = matrix;
}
}
