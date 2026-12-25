#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/camera_globals.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_track.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/particle.h"
#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int EffectBone_FollowActor(int, int);
extern int EffectBone_Follow(int, int);
extern int EffectBone_Place(int, int);
int Camera_TestSphere(void *, Vec3 *, float);
}

int FieldEffect_PlaceOnBone(Effect *effect, int arg1)
{
    Mat4 m;
    Vfpu_Mat4Identity(&m);
    if (effect) {
        Mat4 r;
        Model_GetWorldMatrixById((Model *)(((char *)effect->target) + 0x3F0), effect->bone, &m);
        Mat4_Set((Mat4A *)r.m, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10],
            m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
        Mat4_NormalizeAxes(&r);
        {
            Mat4 *q = &r;
            m = *q;
        }
    }
    Effect_SetMatrix(effect, &m);
    return 1;
}

struct C {
    float r, g, b, a;
};

struct O {
    char p[0x40];
    Vec3A pos;
    char q[0x90];
    void *cb;
    char r[12];
    void *act;
    char s[0x3C];
    C col;
};

inline Vec3WA SetPos(void *a)
{
    Vec3WA r;
    Vec3WA *p = Actor_BackupPos((Actor *)a);
    if (p)
        r = *p;
    return r;
}

inline Vec3WA GPos(GameCamera *camera)
{
    Vec3WA r;
    r.x = camera->target.x;
    r.y = camera->target.y;
    r.z = camera->target.z;
    return r;
}

int FieldEffect_UpdateDistanceFade(void *o, int kind, float dist)
{
    C c;
    Vec3WA d;
    Vec3WA pos;
    Vec3WA t;
    Vec3WA u;
    Vec3WA *pu = &u;
    void *act;
    int ret = 1;
    void *a = Actor_FindByKind(g_Camera->actorKind);
    act = ((O *)o)->act;
    if (dist < 0.0f || !act)
        return 0;
    switch (kind) {
    case 3:
    case 4:
    case 6:
    case 7: {
        Vec3WA *p = Actor_BackupPos((Actor *)act);
        if (p)
            t = *p;
        pos = t;
    } break;
    case 5:
        pos.x = ((O *)o)->pos.x;
        pos.y = ((O *)o)->pos.y;
        pos.z = ((O *)o)->pos.z;
        break;
    }
    float x = pos.x, y = pos.y, z = pos.z;
    if (a)
        Actor_GetPos((Actor *)a, &d);
    else {
        GameCamera *camera = g_Camera;
        u.x = camera->target.x;
        u.y = camera->target.y;
        u.z = camera->target.z;
        d = u;
    }
    d.x -= x;
    d.y -= y;
    d.z -= z;
    float k = (dist - Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z)) / 5.0f;
    if (k > 1.0f)
        k = 1.0f;
    else if (k <= 0.0f)
        k = 0.0f;
    c.r = 1.0f;
    c.g = 1.0f;
    c.b = 1.0f;
    c.a = k;
    ((O *)o)->col = c;
    if (k == 0.0f) {
        ((O *)o)->cb = FieldEffect_IsVisible;
        ret = 0;
    } else
        ((O *)o)->cb = 0;
    return ret;
}

void FieldEffect_Clear(void)
{
    EffectSlots_Clear();
}

void FieldEffect_SpawnAt(int a, Vec3WA *b)
{
    EffectSlots_SpawnAt(a, (Vec3 *)b);
}

Effect *FieldEffect_Attach(Actor *actor, int id, int bone, int mode, float range)
{
    return EffectSlots_Attach(actor, id, bone, mode, range);
}

void FieldEffect_Spawn(int a)
{
    EffectSlots_Spawn((void *)a);
}

void FieldEffect_Add(Effect *effect)
{
    EffectSlots_Add(effect);
}

void FieldEffect_DeleteById(int a)
{
    EffectSlots_DeleteById(a);
}

void FieldEffect_DeleteByKey2(int a)
{
    EffectSlots_DeleteByKey2(a);
}

void FieldEffect_DeleteFirstByActor(const char *name, int id)
{
    EffectSlots_DeleteFirstByActor(name, id);
}

void FieldEffect_DeleteEventEffects(void)
{
    EffectSlots_DeleteEventEffects();
}

void FieldEffect_DeleteByTarget(int a)
{
    EffectSlots_DeleteByTarget(a);
}

void FieldEffect_Delete(int a)
{
    EffectSlots_Delete((void *)a);
}

int FieldEffect_CountById(int a)
{
    return EffectSlots_CountById(a);
}

int FieldEffect_CountByActor(const char *name)
{
    return EffectSlots_CountByActor(name);
}

Effect *FieldEffect_GetById(int id, int index)
{
    return EffectSlots_GetById(id, index);
}

Effect *FieldEffect_GetByActor(const char *name, int index)
{
    return EffectSlots_GetByActor(name, index);
}

Effect *FieldEffect_FindById(int id)
{
    return EffectSlots_FindById(id);
}

Effect *FieldEffect_FindByKey2(int key)
{
    return EffectSlots_FindByKey2(key);
}

void FieldEffect_RemoveFinished(void)
{
    EffectSlots_RemoveFinished();
}

int FieldEffect_UpdateMode3(int x, float *p)
{
    int b = 1;
    int a = EffectBone_FollowActor(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 3, *p);
    return a != 0 && b != 0;
}

int FieldEffect_UpdateMode4(int x, float *p)
{
    int b = 1;
    int a = EffectBone_Follow(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 4, *p);
    return a != 0 && b != 0;
}

int FieldEffect_UpdateMode5(int x, float *p)
{
    int b = 1;
    int a = EffectBone_Place(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 5, *p);
    return a != 0 && b != 0;
}

int FieldEffect_UpdateMode6(int x, float *p)
{
    int b = 1;
    int a = FieldEffect_PlaceOnBone((Effect *)x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 6, *p);
    return a != 0 && b != 0;
}

int FieldEffect_UpdateMode7(int x, float *p)
{
    int b = 1;
    int a = FieldEffect_MoveParticles((void *)x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 7, *p);
    return a != 0 && b != 0;
}

struct Mdl {
    char p0[0x40];
    float x, y, z;
    char p4C[0x44];
    short flags;
    short ids[32];
};

extern "C" {
Mat44A EffectBone_GetTranslation(Mdl *);
}

int FieldEffect_MoveParticles(void *mdl, int arg1)
{
    if (!((Mdl *)mdl))
        return 1;
    Mat44A a = EffectBone_GetTranslation((Mdl *)mdl);
    EffectContext_UpdateFrustum();
    EffectContext_BeginUpdate((Effect *)((Mdl *)mdl));
    int changed = 0;
    for (int i = 0; i < 32; i++) {
        EffectTrack *track = (EffectTrack *)EffectTrackPool_Get(((Mdl *)mdl)->ids[i]);
        if (!track)
            continue;
        for (int j = 0; j < track->emitterCount; j++) {
            Emitter *emitter = (Emitter *)EmitterPool_Get(track->emitterIds[j]);
            if (!emitter)
                continue;
            for (Particle *particle = ParticleList_First(&emitter->particles); particle;
                particle = ParticleList_Next(&emitter->particles)) {
                Mat44A b;
                if (particle->state & 2)
                    continue;
                if (particle->flags & 0x10) {
                    particle->flags |= 0x40;
                    particle->attachMatrix = a;
                }
                Vfpu_Mat4Copy(&b, &particle->attachMatrix);
                Mat44A *n = (Mat44A *)ParticlePool_GetMatrix(particle->node);
                if (n && (particle->flags & 0x40)) {
                    n->m[3][0] = n->m[3][0] - ((Mdl *)mdl)->x + b.m[3][0];
                    n->m[3][1] = n->m[3][1] - ((Mdl *)mdl)->y + b.m[3][1];
                    n->m[3][2] = n->m[3][2] - ((Mdl *)mdl)->z + b.m[3][2];
                    if (particle->model) {
                        EffectModel_SetScale((EffectModel *)particle->model, n->m[3][0], n->m[3][1], n->m[3][2]);
                        EffectModel_SetRotation((EffectModel *)particle->model, n);
                        EffectModel_UpdateMatrix((EffectModel *)particle->model);
                    }
                    changed = 1;
                }
            }
            if (changed)
                Emitter_BuildQuads(emitter);
        }
    }
    ((Mdl *)mdl)->x = a.m[3][0];
    ((Mdl *)mdl)->y = a.m[3][1];
    ((Mdl *)mdl)->z = a.m[3][2];
    ((Mdl *)mdl)->flags |= 0x40;
    return 1;
}

int FieldEffect_IsVisible(void)
{
    return 0;
}

static inline int check_flags(struct Effect *a0, struct Actor *p1)
{
    int flag = 1;
    if (a0->key != 0x022C5000 && (p1->flags & 0x20))
        flag = 0;
    if (p1->stateFlags & 0x4000)
        flag = 0;
    if (!(g_GameState.flags & GAME_DUNGEON)) {
        if (!(p1->flags & 0x1000) && (p1->flags & 4) && !Event_IsActive())
            flag = 0;
    } else {
        if (!(p1->flags & 0x1000) && (p1->flags & 4))
            flag = 0;
    }
    return flag;
}

int FieldEffect_FollowActor(Effect *a0, Actor *a1)
{
    struct Actor *p1 = a1;
    int flag = check_flags(a0, p1);
    struct Vec4A col;
    struct Vec4A *pc = &col;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = 1.0f - (float)p1->fadeStep / 5.0f;
    (*(Vec4A *)&a0->color) = col;
    if (a0->flags & 0x20) {
        struct Mat44A m;
        memcpy(&m, ((Mat44A *)&p1->right), 0x40);
        m.m[3][0] += a0->position.x;
        m.m[3][1] += a0->position.y;
        m.m[3][2] += a0->position.z;
        Effect_SetMatrix(a0, &m);
    }
    if (!flag || p1->fadeStep == 5) {
        a0->drawCallback = FieldEffect_IsVisible;
        switch (p1->hidden) {
        case 0:
            return 1;
        }
    } else {
        a0->drawCallback = 0;
        switch (p1->hidden) {
        case 0:
            return 1;
        }
    }
    return 0;
}

static inline int check_flags(struct Actor *p1)
{
    int flag = 1;
    if (p1->stateFlags & 0x02000000)
        flag = 0;
    if (p1->flags & 0x20)
        flag = 0;
    if (Event_IsActive())
        flag = 0;
    if (!(p1->flags & 0x1000) && (p1->flags & 4) && !Event_IsActive())
        flag = 0;
    return flag;
}

int FieldEffect_FollowActorAlways(Effect *a0, Actor *a1)
{
    struct Actor *p1 = a1;
    int flag = check_flags(p1);
    struct Vec4A col;
    struct Vec4A *pc = &col;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = 1.0f - (float)p1->fadeStep / 5.0f;
    (*(Vec4A *)&a0->color) = col;
    if (a0->flags & 0x20) {
        struct Mat44A m;
        memcpy(&m, ((Mat44A *)&p1->right), 0x40);
        m.m[3][0] += a0->position.x;
        m.m[3][1] += a0->position.y;
        m.m[3][2] += a0->position.z;
        Effect_SetMatrix(a0, &m);
    }
    if (!flag || p1->fadeStep == 5) {
        a0->drawCallback = FieldEffect_IsVisible;
        switch (p1->hidden) {
        case 0:
            return 1;
        }
    } else {
        a0->drawCallback = 0;
        switch (p1->hidden) {
        case 0:
            return 1;
        }
    }
    return 0;
}

typedef struct FadeRange {
    float distance;
    float radius;
} FadeRange;

int FieldEffect_UpdateFadeRange(Effect *effect, void *arg)
{
    FadeRange *range = (FadeRange *)arg;
    Vec4A col;
    Vec3WA pos;
    Vec3WA tmp;
    Vec4A *pc = &col;
    Vec3WA *pt = &tmp;
    void *actor;
    float alpha;
    int ret = 1;
    actor = Actor_FindByKind(g_Camera->actorKind);
    if (actor) {
        Actor_GetPos((Actor *)actor, &pos);
    } else {
        tmp.x = g_Camera->target.x;
        tmp.y = g_Camera->target.y;
        tmp.z = g_Camera->target.z;
        pos = tmp;
    }
    pos.x -= effect->position.x;
    pos.y -= effect->position.y;
    pos.z -= effect->position.z;
    alpha = (range->distance - Vfpu_Sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z)) / 5.0f;
    if (alpha > 1.0f)
        alpha = 1.0f;
    else if (alpha <= 0.0f)
        alpha = 0.0f;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = alpha;
    (*(Vec4A *)&effect->color) = col;
    if (alpha == 0.0f || !Camera_TestSphere(&g_Camera->camera.dirty, &effect->position, range->radius)) {
        effect->drawCallback = (void *)FieldEffect_IsVisible;
        ret = 0;
    } else {
        effect->drawCallback = 0;
    }
    return ret;
}

typedef struct Src {
    char pad00[0xEC];
    int flags;
    char padF0[0x80];
    Vec3 pos1;
    char pad17C[0x14];
    Vec3 pos2;
    char pad19C[0x10];
    float alpha;
} Src;

static inline void SetWhite(Vec4 *out, const Src *s)
{
    Vec4 c;
    c.x = 1.0f;
    c.y = 1.0f;
    c.z = 1.0f;
    c.w = s->alpha;
    *out = c;
}

int FieldEffect_FollowObj(Effect *effect, void *sArg)
{
    Src *s = (Src *)sArg;
    effect->position = s->pos1;
    effect->rotation = s->pos2;
    SetWhite(&effect->color, s);
    if (s->flags & 0x10000) {
        effect->drawCallback = FieldEffect_IsVisible;
        return 0;
    }
    effect->drawCallback = 0;
    return 1;
}

struct S1;

struct S1 {
    float value;
};

int FieldEffect_UpdateTimeScale(Effect *p0, void *p1Arg)
{
    S1 *p1 = (S1 *)p1Arg;
    p0->timeScale = p1->value;
    return 0x1;
}

void FieldEffect_SpawnWithAlpha(int n)
{
    struct Effect *effect = (Effect *)EffectSystem_CreateWithCallback(0x22C3001, 1, (unsigned char *)FieldEffect_Add);
    if (effect) {
        Vec4 c;
        c.x = 1.0f;
        c.y = 1.0f;
        c.z = 1.0f;
        c.w = (float)n * 0.25f;
        effect->color = c;
    }
}
