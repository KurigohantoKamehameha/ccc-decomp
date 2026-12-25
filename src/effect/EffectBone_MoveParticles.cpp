#include "game/effect.h"
#include "game/effect_context_funcs.h"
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

struct __attribute__((aligned(16))) RawMat4 {
    int m[16];
};

extern "C" {
RawMat4 EffectBone_GetTranslation(Effect *);

int EffectBone_MoveParticles(void *effect)
{
    if (effect) {
        RawMat4 translation = EffectBone_GetTranslation((Effect *)effect);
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
                    if (particle->state & 2)
                        continue;
                    if (particle->flags & 0x10) {
                        particle->flags |= 0x40;
                        *(RawMat4 *)&particle->attachMatrix = translation;
                    }
                    if (particle->flags & 0x40) {
                        Mat44A world;
                        Vfpu_Mat4Copy(&world, &particle->attachMatrix);
                        ParticleNode *matrix = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
                        if (matrix) {
                            matrix->matrix.m[12] += world.m[3][0];
                            matrix->matrix.m[13] += world.m[3][1];
                            matrix->matrix.m[14] += world.m[3][2];
                            if (particle->model) {
                                EffectModel_SetScale((EffectModel *)particle->model, matrix->matrix.m[12],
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
}
