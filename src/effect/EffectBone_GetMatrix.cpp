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
    Mat4 m;
    Vfpu_Mat4Identity(&m);
    if (model) {
        Mat4 r;
        Model_GetWorldMatrixById((Model *)(model->skel + 0x3F0), model->bone, &m);
        Mat4_Set((Mat4A *)r.m, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10],
            m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
        Mat4_NormalizeAxes(&r);
        {
            Mat4 *result = &r;
            m = *result;
        }
    }
    *out = m;
}
}
