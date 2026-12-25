#include "game/actor_funcs.h"
#include "game/bone_model.h"
#include "game/effect.h"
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

int EffectBone_Follow(void *target)
{
    int one = 1;
    if (target) {
        Mat4 copy;
        Mat4 result;
        EffectBone_GetMatrix(&result, (BoneModel *)target);
        copy = result;
        Effect_SetMatrix((Effect *)target, &copy);
    }
    return one;
}

int EffectBone_Place(Target *target)
{
    int one = 1;
    if (target && !(((Effect *)target)->fF4 & 1)) {
        Mat4 copy;
        Mat4 result;
        EffectBone_GetTranslation(&result, (BoneModel *)target);
        copy = result;
        Effect_SetMatrix((Effect *)target, &copy);

        short state = ((Effect *)target)->flags;
        ((Effect *)target)->flags = state | 0x40;
        unsigned short flags = ((Effect *)target)->fF4;
        ((Effect *)target)->fF4 = flags | 1;
    }
    return one;
}
