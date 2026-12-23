#include "game/vec.h"
#include "game/emitter.h"
struct Mdl { char p0[0x40]; float x, y, z; char p4C[0x90 - 0x4C]; short flags; short ids[32]; };
struct Grp { char p0[8]; short ids[0x21]; unsigned char f4A, n; };

struct Node { char p0[0x40]; Mat44A m; char p80[0x1A4 - 0x80]; void *link; char p1A8[0x23C - 0x1A8]; signed char f23C, f23D; short id; };
extern "C" {
Mat44A func_0883BD54(Mdl *);
void EffectContext_UpdateFrustum(void);
void EffectContext_BeginUpdate(Mdl *);
Grp *EffectTrackPool_Get(int);
Emitter *EmitterPool_Get(int);
Node *ParticleList_First(void *);
Node *ParticleList_Next(void *);
void func_08998B90(Mat44A *, const Mat44A *);
Mat44A *ParticlePool_GetMatrix(int);
void EffectModel_SetScale(void *, float, float, float);
void EffectModel_SetRotation(void *, Mat44A *);
void EffectModel_UpdateMatrix(void *);
void Emitter_BuildQuads(Emitter *);
int FieldEffect_MoveParticles(Mdl *mdl) {
    if (!mdl) return 1;
    Mat44A a = func_0883BD54(mdl);
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate(mdl);
    int changed = 0;
    for (int i = 0; i < 32; i++) {
        Grp *g = EffectTrackPool_Get(mdl->ids[i]);
        if (!g) continue;
        for (int j = 0; j < g->n; j++) {
            Emitter *o = EmitterPool_Get(g->ids[j]);
            if (!o) continue;
            for (Node *q = ParticleList_First(((char *)&o->particles)); q; q = ParticleList_Next(((char *)&o->particles))) {
                Mat44A b;
                if (q->f23C & 2) continue;
                if (q->f23D & 0x10) {
                    q->f23D |= 0x40;
                    q->m = a;
                }
                func_08998B90(&b, &q->m);
                Mat44A *n = ParticlePool_GetMatrix(q->id);
                if (n && (q->f23D & 0x40)) {
                    n->m[3][0] = n->m[3][0] - mdl->x + b.m[3][0];
                    n->m[3][1] = n->m[3][1] - mdl->y + b.m[3][1];
                    n->m[3][2] = n->m[3][2] - mdl->z + b.m[3][2];
                    if (q->link) {
                        EffectModel_SetScale(q->link, n->m[3][0], n->m[3][1], n->m[3][2]);
                        EffectModel_SetRotation(q->link, n);
                        EffectModel_UpdateMatrix(q->link);
                    }
                    changed = 1;
                }
            }
            if (changed) Emitter_BuildQuads(o);
        }
    }
    mdl->x = a.m[3][0];
    mdl->y = a.m[3][1];
    mdl->z = a.m[3][2];
    mdl->flags |= 0x40;
    return 1;
}
}
