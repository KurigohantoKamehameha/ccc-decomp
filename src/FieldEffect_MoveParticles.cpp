#include "game/particle.h"
#include "game/vec.h"
#include "game/emitter.h"
#include "game/effect_track.h"
#include "game/emitter_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/field_effect_funcs.h"

struct Mdl {
    char p0[0x40];
    float x, y, z;
    char p4C[0x44];
    short flags;
    short ids[32];
};

extern "C" {
Mat44A EffectBone_GetTranslation(Mdl *);

int FieldEffect_MoveParticles(void *mdl, int arg1)
{
    if (!((Mdl *)mdl))
        return 1;
    Mat44A a = EffectBone_GetTranslation((Mdl *)mdl);
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Effect *)((Mdl *)mdl));
    int changed = 0;
    for (int i = 0; i < 32; i++) {
        EffectTrack *g = (EffectTrack *)EffectTrackPool_Get(((Mdl *)mdl)->ids[i]);
        if (!g)
            continue;
        for (int j = 0; j < g->emitterCount; j++) {
            Emitter *o = (Emitter *)EmitterPool_Get(g->emitterIds[j]);
            if (!o)
                continue;
            for (Particle *q = ParticleList_First(&o->particles); q;
                q = ParticleList_Next(&o->particles)) {
                Mat44A b;
                if (q->state & 2)
                    continue;
                if (q->flags & 0x10) {
                    q->flags |= 0x40;
                    q->attachMatrix = a;
                }
                Vfpu_Mat4Copy(&b, &q->attachMatrix);
                Mat44A *n = (Mat44A *)ParticlePool_GetMatrix(q->node);
                if (n && (q->flags & 0x40)) {
                    n->m[3][0] = n->m[3][0] - ((Mdl *)mdl)->x + b.m[3][0];
                    n->m[3][1] = n->m[3][1] - ((Mdl *)mdl)->y + b.m[3][1];
                    n->m[3][2] = n->m[3][2] - ((Mdl *)mdl)->z + b.m[3][2];
                    if (q->model) {
                        EffectModel_SetScale((EffectModel *)q->model, n->m[3][0], n->m[3][1], n->m[3][2]);
                        EffectModel_SetRotation((EffectModel *)q->model, n);
                        EffectModel_UpdateMatrix((EffectModel *)q->model);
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
