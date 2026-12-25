#include "game/effect_context_funcs.h"
#include "game/effect_follow_funcs.h"
#include "game/effect_follow_globals.h"
#include "game/effect_model_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EffectFollow_SetTarget(int target)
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

struct Mat {
    float m[12];
    Vec2WA t;
};

struct Src {
    virtual void f0();
    virtual Vec2WA Get();
};

struct Node {
    char p[0x30];
    float x, y, z;
};

struct Unit {
    char p[0x40];
    Mat matrix;
    char q[0x124];
    void *model;
    char r[0x94];
    signed char state, flags;
    short node;
};

struct Group {
    char p[0xE0];
    char list[4];
};

struct Ent {
    char p[8];
    short emitterIds[1];
    char q[0x41];
    unsigned char emitterCount;
};

struct Eff {
    char p[0x92];
    short trackIds[32];
};

int EffectFollow_Update(void *effect)
{
    Mat matrix;
    Vfpu_Mat4Identity(&matrix);
    if ((*(Src **)&g_EffectFollowTarget)) {
        Vec2WA pos = (*(Src **)&g_EffectFollowTarget)->Get();
        pos.x -= 240.0f;
        pos.y -= 136.0f;
        pos.y = -pos.y;
        matrix.t.x = pos.x;
        matrix.t.y = pos.y;
    }
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Effect *)((Eff *)effect));
    for (int i = 0; i < 32; i++) {
        Ent *track = (Ent *)EffectTrackPool_Get(((Eff *)effect)->trackIds[i]);
        if (!track)
            continue;
        for (int j = 0; j < track->emitterCount; j++) {
            Group *emitter = (Group *)EmitterPool_Get(track->emitterIds[j]);
            if (!emitter)
                continue;
            int movedCount = 0;
            for (Unit *particle = (Unit *)ParticleList_First((ParticleList *)emitter->list); particle;
                particle = (Unit *)ParticleList_Next((ParticleList *)emitter->list)) {
                if (particle->state & 2)
                    continue;
                if (particle->flags & 0x10) {
                    particle->flags |= 0x40;
                    particle->matrix = matrix;
                }
                if (!(particle->flags & 0x40))
                    continue;
                Mat world;
                Vfpu_Mat4Copy((Mat44A *)&world, (const Mat44A *)&particle->matrix);
                Node *partMatrix = (Node *)ParticlePool_GetMatrix(particle->node);
                if (partMatrix) {
                    partMatrix->x += world.t.x;
                    partMatrix->y += world.t.y;
                    partMatrix->z += *(float *)&world.t.z;
                    if (particle->model) {
                        EffectModel_SetScale(
                            (EffectModel *)particle->model, partMatrix->x, partMatrix->y, partMatrix->z);
                        EffectModel_SetRotation((EffectModel *)particle->model, (Mat44A *)partMatrix);
                        EffectModel_UpdateMatrix((EffectModel *)particle->model);
                    }
                }
                movedCount++;
            }
            if (movedCount)
                Emitter_BuildQuads((Emitter *)emitter);
        }
    }
    return 1;
}
