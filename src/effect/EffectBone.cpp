#include "game/addr.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/bone_model.h"
#include "game/effect.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_track.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/types.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EffectBone_GetMatrix(Mat4 *out, BoneModel *model)
{
    Mat4 matrix;
    Vfpu_Mat4Identity(&matrix);
    if (model) {
        Mat4 normalized;
        Model_GetWorldMatrixById(&((Actor *)((Effect *)model)->target)->model, ((Effect *)model)->bone, &matrix);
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

Mat4 EffectBone_GetTranslation(BoneModel *model)
{
    BoneTransform transform;
    Vec4 position;
    Mat4 original;

    EffectBone_GetMatrix(&original, model);
    transform.matrix = original;
    position = transform.parts.position;
    Vfpu_Mat4Identity(&transform.matrix);
    transform.parts.position = position;
    return transform.matrix;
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
    if (target && !(((Effect *)target)->boneFlags & EFFECT_PLACED_ON_BONE)) {
        Mat4 copy;
        copy = EffectBone_GetTranslation((BoneModel *)target);
        Effect_SetMatrix((Effect *)target, &copy);

        short state = ((Effect *)target)->flags;
        ((Effect *)target)->flags = state | EFFECT_KEEPS_MATRIX;
        unsigned short flags = ((Effect *)target)->boneFlags;
        ((Effect *)target)->boneFlags = flags | EFFECT_PLACED_ON_BONE;
    }
    return one;
}

int EffectBone_MoveParticles(void *effect)
{
    if (effect) {
        Mat4 translation = EffectBone_GetTranslation((BoneModel *)effect);
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate((Effect *)effect);
        for (int i = 0; i < 32; i++) {
            EffectTrack *track = (EffectTrack *)EffectTrackPool_Get(((Effect *)effect)->trackIds[i]);
            if (!track)
                continue;
            for (int j = 0; j < track->emitterCount; j++) {
                Emitter *emitter = (Emitter *)EmitterPool_Get(track->emitterIds[j]);
                if (!emitter)
                    continue;
                int movedCount = 0;
                for (Particle *particle = ParticleList_First(&emitter->particles); particle;
                    particle = ParticleList_Next(&emitter->particles)) {
                    if (particle->state & PARTICLE_DEAD)
                        continue;
                    if (particle->flags & PARTICLE_NEW) {
                        particle->flags |= PARTICLE_ATTACHED;
                        *(Mat4 *)&particle->attachMatrix = translation;
                    }
                    if (particle->flags & PARTICLE_ATTACHED) {
                        Mat44A world;
                        Vfpu_Mat4Copy(&world, &particle->attachMatrix);
                        ParticleNode *matrix = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
                        if (matrix) {
                            matrix->matrix.m[12] += world.m[3][0];
                            matrix->matrix.m[13] += world.m[3][1];
                            matrix->matrix.m[14] += world.m[3][2];
                            if (particle->model) {
                                EffectModel_SetPosition((EffectModel *)particle->model, matrix->matrix.m[12],
                                    matrix->matrix.m[13], matrix->matrix.m[14]);
                                EffectModel_SetRotation((EffectModel *)particle->model, (Mat44A *)matrix);
                                EffectModel_UpdateMatrix((EffectModel *)particle->model);
                            }
                        }
                        movedCount++;
                    }
                }
                if (movedCount)
                    Emitter_BuildQuads(emitter);
            }
        }
    }
    return 1;
}
