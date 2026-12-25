#include "game/actor_funcs.h"
#include "game/bone_model.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_funcs.h"
#include "game/vfpu_funcs.h"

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

int EffectBone_FollowActor(BoneModel *model)
{
    int result = 1;
    if (!model)
        return result;

    {
        BoneTransform transform;
        Vec4 position;
        Mat4 original;

        EffectBone_GetMatrix(&original, model);
        transform.matrix = original;
        position = transform.parts.position;
        Vfpu_Mat4Identity(&transform.matrix);

        struct Actor *actor = model->actor;
        if (model->f160 != 0x11F4005) {
            if (model->f160 != 0x11F4004) {
                BoneRotation rotation;
                Vec4 angles;
                BoneRotation *source = (BoneRotation *)Actor_GetRotation(actor);
                if (source)
                    rotation = *source;
                angles.x = rotation.x;
                angles.y = rotation.y;
                angles.z = rotation.z;
                angles.w = 1.0f;
                sceVfpuMatrix4Rot(&transform.matrix, &transform.matrix, &angles);
            }
        }

        transform.parts.position = position;
        Effect_SetMatrix((Effect *)model, &transform.matrix);
    }
    return result;
}

struct Mat {
    int m[16];
};

int EffectBone_Follow(void *target)
{
    int one = 1;
    if (target) {
        Mat copy;
        Mat result;
        EffectBone_GetMatrix((Mat4 *)&result, (BoneModel *)target);
        copy = result;
        Effect_SetMatrix((Effect *)target, &copy);
    }
    return one;
}

struct Matrix {
    int elements[16];
};

struct Target {
    char pad[0x90];
    short state;
    char gap[0x62];
    unsigned short flags;
};

int EffectBone_Place(Target *target)
{
    int one = 1;
    if (target && !(target->flags & 1)) {
        Matrix copy;
        Matrix result;
        EffectBone_GetTranslation((Mat4 *)&result, (BoneModel *)target);
        copy = result;
        Effect_SetMatrix((Effect *)target, &copy);

        short state = target->state;
        target->state = state | 0x40;
        unsigned short flags = target->flags;
        target->flags = flags | 1;
    }
    return one;
}
