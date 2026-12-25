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

void EffectFollow_SetTarget(int x)
{
    g_EffectFollowTarget = x;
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

int EffectFollow_Update(void *eff)
{
    Mat m;
    Vfpu_Mat4Identity(&m);
    if ((*(Src **)&g_EffectFollowTarget)) {
        Vec2WA pos = (*(Src **)&g_EffectFollowTarget)->Get();
        pos.x -= 240.0f;
        pos.y -= 136.0f;
        pos.y = -pos.y;
        m.t.x = pos.x;
        m.t.y = pos.y;
    }
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Effect *)((Eff *)eff));
    for (int i = 0; i < 32; i++) {
        Ent *ent = (Ent *)EffectTrackPool_Get(((Eff *)eff)->trackIds[i]);
        if (!ent)
            continue;
        for (int j = 0; j < ent->emitterCount; j++) {
            Group *g = (Group *)EmitterPool_Get(ent->emitterIds[j]);
            if (!g)
                continue;
            int n = 0;
            for (Unit *u = (Unit *)ParticleList_First((ParticleList *)g->list); u;
                u = (Unit *)ParticleList_Next((ParticleList *)g->list)) {
                if (u->state & 2)
                    continue;
                if (u->flags & 0x10) {
                    u->flags |= 0x40;
                    u->matrix = m;
                }
                if (!(u->flags & 0x40))
                    continue;
                Mat t;
                Vfpu_Mat4Copy((Mat44A *)&t, (const Mat44A *)&u->matrix);
                Node *q = (Node *)ParticlePool_GetMatrix(u->node);
                if (q) {
                    q->x += t.t.x;
                    q->y += t.t.y;
                    q->z += *(float *)&t.t.z;
                    if (u->model) {
                        EffectModel_SetScale((EffectModel *)u->model, q->x, q->y, q->z);
                        EffectModel_SetRotation((EffectModel *)u->model, (Mat44A *)q);
                        EffectModel_UpdateMatrix((EffectModel *)u->model);
                    }
                }
                n++;
            }
            if (n)
                Emitter_BuildQuads((Emitter *)g);
        }
    }
    return 1;
}
