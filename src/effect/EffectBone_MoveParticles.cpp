#include "game/particle_list_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/emitter_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/vfpu_funcs.h"

typedef signed char signed_char;

struct __attribute__((aligned(16))) Mi {
    int m[16];
};

struct __attribute__((aligned(16))) Mt {
    float m[3][4];
    float x, y, z, w;
};

struct Obj {
    char pad0[0x92];
    short trackIds[32];
};

struct Nd {
    char pad0[0x8];
    short emitterIds[33];
    char pad4A[0x1];
    unsigned char emitterCount;
    char pad4C[0x14];
};

struct Lk {
    int a;
};

struct Tg {
    char pad0[0xE0];
    Lk particles;
};

struct Yv {
    char pad0[0x30];
    float x;
    float y;
    float z;
};

struct Xn {
    char pad0[0x40];
    Mi matrix;
    char pad80[0x124];
    int *model;
    char pad1A8[0x94];
    signed_char state;
    signed_char flags;
    short node;
};

extern "C" {
Mi EffectBone_GetTranslation(Obj *);

int EffectBone_MoveParticles(void *effect)
{
    if ((Obj *)effect) {
        Mi translation = EffectBone_GetTranslation((Obj *)effect);
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate((Effect *)((Obj *)effect));
        for (int i = 0; i < 32; i++) {
            Nd *track = (Nd *)EffectTrackPool_Get(((Obj *)effect)->trackIds[i]);
            if (!track)
                continue;
            for (int j = 0; j < track->emitterCount; j++) {
                Tg *emitter = (Tg *)EmitterPool_Get(track->emitterIds[j]);
                if (!emitter)
                    continue;
                int movedCount = 0;
                for (Xn *particle = (Xn *)ParticleList_First((ParticleList *)&emitter->particles); particle;
                    particle = (Xn *)ParticleList_Next((ParticleList *)&emitter->particles)) {
                    if (particle->state & 2)
                        continue;
                    if (particle->flags & 0x10) {
                        particle->flags |= 0x40;
                        particle->matrix = translation;
                    }
                    if (particle->flags & 0x40) {
                        Mt world;
                        Vfpu_Mat4Copy((Mat44A *)&world, (const Mat44A *)&particle->matrix);
                        Yv *matrix = (Yv *)ParticlePool_GetMatrix(particle->node);
                        if (matrix) {
                            matrix->x += world.x;
                            matrix->y += world.y;
                            matrix->z += world.z;
                            if (particle->model) {
                                EffectModel_SetScale((EffectModel *)particle->model, matrix->x, matrix->y, matrix->z);
                                EffectModel_SetRotation((EffectModel *)particle->model, (Mat44A *)matrix);
                                EffectModel_UpdateMatrix((EffectModel *)particle->model);
                            }
                        }
                        movedCount++;
                    }
                }
                if (movedCount)
                    Emitter_BuildQuads((Emitter *)emitter);
            }
        }
    }
    return 1;
}
}
