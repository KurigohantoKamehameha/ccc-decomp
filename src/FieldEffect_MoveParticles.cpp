#include "game/particle.h"
#include "game/vec.h"
#include "game/emitter.h"
#include "game/effect_track.h"

struct Mdl {
    char p0[0x40];
    float x, y, z;
    char p4C[0x44];
    short flags;
    short ids[32];
};

extern "C" {
Mat44A EffectBone_GetTranslation(Mdl *);
void EffectContext_UpdateFrustum(void);
void EffectContext_BeginUpdate(Mdl *);
EffectTrack *EffectTrackPool_Get(int);
Emitter *EmitterPool_Get(int);
Particle *ParticleList_First(void *);
Particle *ParticleList_Next(void *);
void Vfpu_Mat4Copy(Mat44A *, const Mat44A *);
Mat44A *ParticlePool_GetMatrix(int);
void EffectModel_SetScale(void *, float, float, float);
void EffectModel_SetRotation(void *, Mat44A *);
void EffectModel_UpdateMatrix(void *);
void Emitter_BuildQuads(Emitter *);

int FieldEffect_MoveParticles(void *mdl, int arg1)
{
    if (!((Mdl *)mdl))
        return 1;
    Mat44A a = EffectBone_GetTranslation((Mdl *)mdl);
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Mdl *)mdl);
    int changed = 0;
    for (int i = 0; i < 32; i++) {
        EffectTrack *g = EffectTrackPool_Get(((Mdl *)mdl)->ids[i]);
        if (!g)
            continue;
        for (int j = 0; j < g->emitterCount; j++) {
            Emitter *o = EmitterPool_Get(g->emitterIds[j]);
            if (!o)
                continue;
            for (Particle *q = ParticleList_First(((char *)&o->particles)); q;
                q = ParticleList_Next(((char *)&o->particles))) {
                Mat44A b;
                if (q->state & 2)
                    continue;
                if (q->flags & 0x10) {
                    q->flags |= 0x40;
                    q->attachMatrix = a;
                }
                Vfpu_Mat4Copy(&b, &q->attachMatrix);
                Mat44A *n = ParticlePool_GetMatrix(q->node);
                if (n && (q->flags & 0x40)) {
                    n->m[3][0] = n->m[3][0] - ((Mdl *)mdl)->x + b.m[3][0];
                    n->m[3][1] = n->m[3][1] - ((Mdl *)mdl)->y + b.m[3][1];
                    n->m[3][2] = n->m[3][2] - ((Mdl *)mdl)->z + b.m[3][2];
                    if (q->model) {
                        EffectModel_SetScale(q->model, n->m[3][0], n->m[3][1], n->m[3][2]);
                        EffectModel_SetRotation(q->model, n);
                        EffectModel_UpdateMatrix(q->model);
                    }
                    changed = 1;
                }
            }
            if (changed)
                Emitter_BuildQuads(o);
        }
    }
    ((Mdl *)mdl)->x = a.m[3][0];
    ((Mdl *)mdl)->y = a.m[3][1];
    ((Mdl *)mdl)->z = a.m[3][2];
    ((Mdl *)mdl)->flags |= 0x40;
    return 1;
}
}
