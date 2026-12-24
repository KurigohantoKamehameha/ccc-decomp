#include "game/funcs.h"
#include "game/protos.h"
#include "game/bone_model.h"
#include "game/actor_funcs.h"

extern "C" {
extern void sceVfpuMatrix4Rot(Mat4 *, Mat4 *, Vec4 *);
extern void Effect_SetMatrix(BoneModel *, Mat4 *);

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
        Effect_SetMatrix(model, &transform.matrix);
    }
    return result;
}
}
