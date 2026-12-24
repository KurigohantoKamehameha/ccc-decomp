#include "game/bone_model.h"
#include "game/actor_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_bone_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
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
}
