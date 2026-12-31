#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_follow_funcs.h"
#include "game/effect_follow_globals.h"
#include "game/effect_model_funcs.h"
#include "game/effect_track.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EffectFollow_SetTarget(Addr target)
{
    g_EffectFollowTarget = target;
}

void EffectFollow_ClearTarget(void)
{
    g_EffectFollowTarget = 0;
}

int EffectFollow_Init(void)
{
    return 1;
}

struct FollowTarget {
    VTABLE
    VIRTUAL(1, void, f0, (), (void *), (self));
    VIRTUAL(2, Vec2WA, Get, (), (void *), (self));
};

int EffectFollow_Update(void *effect)
{
    Mat44A matrix;
    Vfpu_Mat4Identity(&matrix);
    if ((*(REF(FollowTarget) *)&g_EffectFollowTarget)) {
        Vec2WA pos = (*(REF(FollowTarget) *)&g_EffectFollowTarget)->Get();
        pos.x -= 240.0f;
        pos.y -= 136.0f;
        pos.y = -pos.y;
        matrix.m[3][0] = pos.x;
        matrix.m[3][1] = pos.y;
    }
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
                    particle->attachMatrix = matrix;
                }
                if (!(particle->flags & PARTICLE_ATTACHED))
                    continue;
                Mat44A world;
                Vfpu_Mat4Copy(&world, &particle->attachMatrix);
                ParticleNode *partMatrix = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
                if (partMatrix) {
                    partMatrix->matrix.m[12] += world.m[3][0];
                    partMatrix->matrix.m[13] += world.m[3][1];
                    partMatrix->matrix.m[14] += world.m[3][2];
                    if (particle->model) {
                        EffectModel_SetPosition((EffectModel *)particle->model, partMatrix->matrix.m[12],
                            partMatrix->matrix.m[13], partMatrix->matrix.m[14]);
                        EffectModel_SetRotation((EffectModel *)particle->model, (Mat44A *)partMatrix);
                        EffectModel_UpdateMatrix((EffectModel *)particle->model);
                    }
                }
                movedCount++;
            }
            if (movedCount)
                Emitter_BuildQuads(emitter);
        }
    }
    return 1;
}
