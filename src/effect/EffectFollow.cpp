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
            Group *group = (Group *)EmitterPool_Get(ent->emitterIds[j]);
            if (!group)
                continue;
            int n = 0;
            for (Unit *unit = (Unit *)ParticleList_First((ParticleList *)group->list); unit;
                unit = (Unit *)ParticleList_Next((ParticleList *)group->list)) {
                if (unit->state & 2)
                    continue;
                if (unit->flags & 0x10) {
                    unit->flags |= 0x40;
                    unit->matrix = m;
                }
                if (!(unit->flags & 0x40))
                    continue;
                Mat t;
                Vfpu_Mat4Copy((Mat44A *)&t, (const Mat44A *)&unit->matrix);
                Node *node = (Node *)ParticlePool_GetMatrix(unit->node);
                if (node) {
                    node->x += t.t.x;
                    node->y += t.t.y;
                    node->z += *(float *)&t.t.z;
                    if (unit->model) {
                        EffectModel_SetScale((EffectModel *)unit->model, node->x, node->y, node->z);
                        EffectModel_SetRotation((EffectModel *)unit->model, (Mat44A *)node);
                        EffectModel_UpdateMatrix((EffectModel *)unit->model);
                    }
                }
                n++;
            }
            if (n)
                Emitter_BuildQuads((Emitter *)group);
        }
    }
    return 1;
}
