#include "game/vec.h"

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

extern "C" {
extern Src *g_EffectFollowTarget;
void Vfpu_Mat4Identity(Mat *);
void EffectContext_UpdateFrustum(void);
void EffectContext_BeginUpdate(Eff *);
Ent *EffectTrackPool_Get(int);
Group *EmitterPool_Get(int);
Unit *ParticleList_First(void *);
Unit *ParticleList_Next(void *);
void Vfpu_Mat4Copy(Mat *, Mat *);
Node *ParticlePool_GetMatrix(int);
void EffectModel_SetScale(void *, float, float, float);
void EffectModel_SetRotation(void *, Node *);
void EffectModel_UpdateMatrix(void *);
void Emitter_BuildQuads(Group *);

int EffectFollow_Update(void *eff)
{
    Mat m;
    Vfpu_Mat4Identity(&m);
    if (g_EffectFollowTarget) {
        Vec2WA pos = g_EffectFollowTarget->Get();
        pos.x -= 240.0f;
        pos.y -= 136.0f;
        pos.y = -pos.y;
        m.t.x = pos.x;
        m.t.y = pos.y;
    }
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Eff *)eff);
    for (int i = 0; i < 32; i++) {
        Ent *ent = EffectTrackPool_Get(((Eff *)eff)->trackIds[i]);
        if (!ent)
            continue;
        for (int j = 0; j < ent->emitterCount; j++) {
            Group *g = EmitterPool_Get(ent->emitterIds[j]);
            if (!g)
                continue;
            int n = 0;
            for (Unit *u = ParticleList_First(g->list); u; u = ParticleList_Next(g->list)) {
                if (u->state & 2)
                    continue;
                if (u->flags & 0x10) {
                    u->flags |= 0x40;
                    u->matrix = m;
                }
                if (!(u->flags & 0x40))
                    continue;
                Mat t;
                Vfpu_Mat4Copy(&t, &u->matrix);
                Node *q = ParticlePool_GetMatrix(u->node);
                if (q) {
                    q->x += t.t.x;
                    q->y += t.t.y;
                    q->z += *(float *)&t.t.z;
                    if (u->model) {
                        EffectModel_SetScale(u->model, q->x, q->y, q->z);
                        EffectModel_SetRotation(u->model, q);
                        EffectModel_UpdateMatrix(u->model);
                    }
                }
                n++;
            }
            if (n)
                Emitter_BuildQuads(g);
        }
    }
    return 1;
}
}
