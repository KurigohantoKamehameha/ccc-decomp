#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/save.h"
#include "game/game_flags.h"

struct __attribute__((aligned(16))) Mat {
    Vec3WA x, y, z, w;
};

extern "C" {
extern Actor g_ActorMgr[4];
int Field_HasFlag(int);
int Event_IsActive(void);
void Model_GetWorldMatrixById(Model *, int, Mat *);
int Sphere_GetOverlap(Vec3WA *, Vec3WA *, float, float, float *);
int CharaId_IsEnemy(int);
void Field_StartBattle(Actor *, Actor *, int, int, float);
Script *Field_GetScript(void);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
}

inline void Copy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    Vec3WA r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
}

inline void Nrm(Vec3WA &o, const Vec3WA &a)
{
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline void operator+=(Vec3WA &a, const Vec3WA &b)
{
    Vec3WA n;
    Vec3WA *p = &n;
    Add(n, a, b);
    a = n;
}

void ActorMgr_CollideActors(void)
{
    if (Field_HasFlag(0x10000000))
        return;
    if (Event_IsActive())
        return;
    ActorLink *n;
    ActorLink *h;
    int i;
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next)
            n->actor->stateFlags &= ~ACTOR_STATE_PUSHED;
    }
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].node;
        for (n = h->next; n != h; n = n->next) {
            Actor *first = n->actor;
            if (!(first->stateFlags & ACTOR_STATE_NEAR_CAMERA) && !(first->flags & ACTOR_ALWAYS_ACTIVE) &&
                first->fadeStep == 5)
                continue;
            if (first->actionFlags & 4)
                continue;
            if (first->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE))
                continue;
            if (first->hidden)
                continue;
            if (first->nextHidden)
                continue;
            for (int j = i; j < 4; j++) {
                ActorLink *k = &g_ActorMgr[j].node;
                for (ActorLink *m = k->next; m != k; m = m->next) {
                    Actor *second = m->actor;
                    if (first == second)
                        continue;
                    if (second->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE))
                        continue;
                    if (!(second->stateFlags & ACTOR_STATE_NEAR_CAMERA) && !(second->flags & ACTOR_ALWAYS_ACTIVE) &&
                        second->fadeStep == 5)
                        continue;
                    if (second->actionFlags & 4)
                        continue;
                    if (second->hidden)
                        continue;
                    if (second->nextHidden)
                        continue;
                    Vec3WA pa, pb, dir;
                    Mat mt;
                    float pen;
                    bool done = false;
                    float ra, rb;
                    if ((*(int *)&g_GameState.flags) & GAME_DUNGEON) {
                        Model_GetWorldMatrixById(&first->model, Actor_GetCollisionNode(first), &mt);
                        pa.x = mt.w.x;
                        pa.y = 0.0f;
                        pa.z = mt.w.z;
                        Model_GetWorldMatrixById(&second->model, Actor_GetCollisionNode(second), &mt);
                        pb.x = mt.w.x;
                        pb.y = 0.0f;
                        pb.z = mt.w.z;
                        ra = first->settings->radius;
                        rb = second->settings->radius;
                    } else {
                        Actor_GetPos(first, &pa);
                        Actor_GetPos(second, &pb);
                        ra = first->settings->radius;
                        rb = second->settings->radius;
                    }
                    if (!Sphere_GetOverlap(&pa, &pb, ra, rb, &pen))
                        continue;
                    if (Actor_IsTargetable(first, 0) && Actor_IsTargetable(second, 0) &&
                        ((*(int *)&g_GameState.flags) & 1) && !((*(int *)&g_GameState.flags) & GAME_BATTLE_PENDING) &&
                        i == 0 && first->kind == 0 && i != j) {
                        if (Field_HasFlag(0x8000000))
                            continue;
                        if (first->blinkTime)
                            continue;
                        if (second->blinkTime)
                            continue;
                        if (CharaId_IsEnemy(second->id)) {
                            Field_StartBattle(first, second, 0, 0, 0.0f);
                            done = true;
                        }
                    }
                    if (first->actionFlags & 8)
                        continue;
                    if (second->actionFlags & 8)
                        continue;
                    if (second->scriptEntry != -1 && first->kind == 0) {
                        Script *s = Field_GetScript();
                        if (s) {
                            Script_PrepareSub(s, second->scriptEntry);
                            Script_RunAt(s, s->pc);
                        }
                    }
                    float wa = first->settings->pushWeight, wb = second->settings->pushWeight;
                    if (!done) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        if (second->flags & (ACTOR_IMMOVABLE | ACTOR_IN_AUTO_BATTLE)) {
                            Actor_GetPos(first, &pa);
                            Vec3WA u;
                            Vec3WA *q = &u;
                            Mul(u, dir, pen);
                            pa += u;
                            pa.y = first->pos.y;
                            Actor_SetPosVec(first, &pa);
                        } else {
                            float sum = wa + wb;
                            Actor_GetPos(first, &pa);
                            Actor_GetPos(second, &pb);
                            Vec3WA u;
                            Mul(u, dir, pen * wb / sum);
                            pa += u;
                            Vec3WA q;
                            Mul(q, dir, pen * wa / sum);
                            Mul(u, q, -1.0f);
                            pb += u;
                            pa.y = first->pos.y;
                            Actor_SetPosVec(first, &pa);
                            pb.y = second->pos.y;
                            Actor_SetPosVec(second, &pb);
                        }
                        first->stateFlags |= ACTOR_STATE_PUSHED;
                        second->stateFlags |= ACTOR_STATE_PUSHED;
                    } else {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        Actor_GetPos(first, &pa);
                        pa.y = first->pos.y;
                        Actor_SetPosVec(first, &pa);
                    }
                }
            }
        }
    }
}
