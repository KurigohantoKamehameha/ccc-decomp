#include "game/vec.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/save.h"
struct __attribute__((aligned(16))) Mat { Vec3WA x, y, z, w; };

extern "C" {
extern Actor g_ActorMgr[4]; int Field_HasFlag(int); int Event_IsActive(void); int Actor_GetCollisionNode(Actor *); void Model_GetWorldMatrixById(Model *, int, Mat *); void Actor_GetPos(Actor *, Vec3WA *);
int Sphere_GetOverlap(Vec3WA *, Vec3WA *, float, float, float *); int Actor_IsTargetable(Actor *, int); int CharaId_IsEnemy(int); void Field_StartBattle(Actor *, Actor *, int, int, float);
Script *Field_GetScript(void);   void Actor_SetPosVec(Actor *, Vec3WA *);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float); void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec3WA r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { Vec3WA r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void operator+=(Vec3WA &a, const Vec3WA &b) { Vec3WA n; Vec3WA *p = &n; Add(n, a, b); a = n; }
extern "C" void ActorMgr_CollideActors(void)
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
            Actor *a = n->actor;
            if (!(a->stateFlags & ACTOR_STATE_NEAR_CAMERA) && !(a->flags & ACTOR_ALWAYS_ACTIVE) && a->fadeStep == 5)
                continue;
            if (a->actionFlags & 4)
                continue;
            if (a->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE))
                continue;
            if (a->hidden)
                continue;
            if (a->nextHidden)
                continue;
            for (int j = i; j < 4; j++) {
                ActorLink *k = &g_ActorMgr[j].node;
                for (ActorLink *m = k->next; m != k; m = m->next) {
                    Actor *b = m->actor;
                    if (a == b)
                        continue;
                    if (b->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE))
                        continue;
                    if (!(b->stateFlags & ACTOR_STATE_NEAR_CAMERA) && !(b->flags & ACTOR_ALWAYS_ACTIVE) && b->fadeStep == 5)
                        continue;
                    if (b->actionFlags & 4)
                        continue;
                    if (b->hidden)
                        continue;
                    if (b->nextHidden)
                        continue;
                    Vec3WA pa, pb, dir;
                    Mat mt;
                    float pen;
                    bool done = false;
                    float ra, rb;
                    if ((*(int *)&g_GameState.flags) & 0x40) {
                        Model_GetWorldMatrixById(&a->model, Actor_GetCollisionNode(a), &mt);
                        pa.x = mt.w.x;
                        pa.y = 0.0f;
                        pa.z = mt.w.z;
                        Model_GetWorldMatrixById(&b->model, Actor_GetCollisionNode(b), &mt);
                        pb.x = mt.w.x;
                        pb.y = 0.0f;
                        pb.z = mt.w.z;
                        ra = a->settings->radius;
                        rb = b->settings->radius;
                    } else {
                        Actor_GetPos(a, &pa);
                        Actor_GetPos(b, &pb);
                        ra = a->settings->radius;
                        rb = b->settings->radius;
                    }
                    if (!Sphere_GetOverlap(&pa, &pb, ra, rb, &pen))
                        continue;
                    if (Actor_IsTargetable(a, 0) && Actor_IsTargetable(b, 0) && ((*(int *)&g_GameState.flags) & 1) && !((*(int *)&g_GameState.flags) & 2) && i == 0 && a->kind == 0 && i != j) {
                        if (Field_HasFlag(0x8000000))
                            continue;
                        if (a->blinkTime)
                            continue;
                        if (b->blinkTime)
                            continue;
                        if (CharaId_IsEnemy(b->id)) {
                            Field_StartBattle(a, b, 0, 0, 0.0f);
                            done = true;
                        }
                    }
                    if (a->actionFlags & 8)
                        continue;
                    if (b->actionFlags & 8)
                        continue;
                    if (b->scriptEntry != -1 && a->kind == 0) {
                        Script *s = Field_GetScript();
                        if (s) {
                            Script_PrepareSub(s, b->scriptEntry);
                            Script_RunAt(s, s->pc);
                        }
                    }
                    float wa = a->settings->pushWeight, wb = b->settings->pushWeight;
                    if (!done) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        if (b->flags & (ACTOR_IMMOVABLE | ACTOR_IN_AUTO_BATTLE)) {
                            Actor_GetPos(a, &pa);
                            Vec3WA u;
                            Vec3WA *q = &u;
                            Mul(u, dir, pen);
                            pa += u;
                            pa.y = a->pos.y;
                            Actor_SetPosVec(a, &pa);
                        } else {
                            float sum = wa + wb;
                            Actor_GetPos(a, &pa);
                            Actor_GetPos(b, &pb);
                            Vec3WA u;
                            Mul(u, dir, pen * wb / sum);
                            pa += u;
                            Vec3WA q;
                            Mul(q, dir, pen * wa / sum);
                            Mul(u, q, -1.0f);
                            pb += u;
                            pa.y = a->pos.y;
                            Actor_SetPosVec(a, &pa);
                            pb.y = b->pos.y;
                            Actor_SetPosVec(b, &pb);
                        }
                        a->stateFlags |= ACTOR_STATE_PUSHED;
                        b->stateFlags |= ACTOR_STATE_PUSHED;
                    } else {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        Actor_GetPos(a, &pa);
                        pa.y = a->pos.y;
                        Actor_SetPosVec(a, &pa);
                    }
                }
            }
        }
    }
}
