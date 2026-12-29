#include "game/sphere_funcs.h"
#include "game/actor_fade.h"
#include "game/actor_kinds.h"
#include "game/field_scene.h"
#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/field_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/model_funcs.h"
#include "game/script_funcs.h"
#include "game/event_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/actor_flag_groups.h"

struct __attribute__((aligned(16))) Mat {
    Vec3WA x, y, z, w;
};

inline void Copy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &out, const Vec3WA &from, const Vec3WA &to)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, &from, &to);
    Copy(out, r);
}

inline void Add(Vec3WA &out, const Vec3WA &from, const Vec3WA &to)
{
    Vec3WA r;
    Vfpu_Vec3Add(&r, &from, &to);
    Copy(out, r);
}

inline void Scale(Vec3WA &out, const Vec3WA &source, float k)
{
    Vec3WA r;
    Vfpu_Vec3Scale(&r, &source, k);
    Copy(out, r);
}

inline void Normalize(Vec3WA &o, const Vec3WA &a)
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
    if (Field_HasFlag(FIELD_NO_OBJECT_COLLISION))
        return;
    if (Event_IsActive())
        return;
    ActorLink *link;
    ActorLink *head;
    int i;
    for (i = 0; i < 4; i++) {
        head = &g_ActorMgr[i].node;
        for (link = head->next; link != head; link = link->next)
            link->actor->stateFlags &= ~ACTOR_STATE_PUSHED;
    }
    for (i = 0; i < 4; i++) {
        head = &g_ActorMgr[i].node;
        for (link = head->next; link != head; link = link->next) {
            Actor *first = link->actor;
            if (!(first->stateFlags & ACTOR_STATE_NEAR_CAMERA) && !(first->flags & ACTOR_ALWAYS_ACTIVE) &&
                first->fadeStep == ACTOR_FADE_STEPS)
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
                ActorLink *link = &g_ActorMgr[j].node;
                for (ActorLink *next = link->next; next != link; next = next->next) {
                    Actor *second = next->actor;
                    if (first == second)
                        continue;
                    if (second->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE))
                        continue;
                    if (!(second->stateFlags & ACTOR_STATE_NEAR_CAMERA) && !(second->flags & ACTOR_ALWAYS_ACTIVE) &&
                        second->fadeStep == ACTOR_FADE_STEPS)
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
                    if (!Sphere_GetOverlap((const Vec3Copy *)&pa, (const Vec3Copy *)&pb, ra, rb, &pen))
                        continue;
                    if (Actor_IsTargetable(first, 0) && Actor_IsTargetable(second, 0) &&
                        ((*(int *)&g_GameState.flags) & 1) && !((*(int *)&g_GameState.flags) & GAME_BATTLE_PENDING) &&
                        i == 0 && first->kind == ACTOR_KIND_PLAYER && i != j) {
                        if (Field_HasFlag(FIELD_NO_TOUCH_BATTLES))
                            continue;
                        if (first->blinkTime)
                            continue;
                        if (second->blinkTime)
                            continue;
                        if (CharaId_IsEnemy(second->id)) {
                            Field_StartBattle((int)first, (int)second, 0, 0, 0.0f);
                            done = true;
                        }
                    }
                    if (first->actionFlags & 8)
                        continue;
                    if (second->actionFlags & 8)
                        continue;
                    if (second->scriptEntry != -1 && first->kind == ACTOR_KIND_PLAYER) {
                        Script *script = (Script *)Field_GetScript();
                        if (script) {
                            Script_PrepareSub(script, second->scriptEntry);
                            Script_RunAt(script, script->pc);
                        }
                    }
                    float wa = first->settings->pushWeight, wb = second->settings->pushWeight;
                    if (!done) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Normalize(t, dir);
                        dir = t;
                        if (second->flags & (ACTOR_IMMOVABLE | ACTOR_IN_AUTO_BATTLE)) {
                            Actor_GetPos(first, &pa);
                            Vec3WA u;
                            Vec3WA *result = &u;
                            Scale(u, dir, pen);
                            pa += u;
                            pa.y = first->pos.y;
                            Actor_SetPosVec(first, &pa);
                        } else {
                            float sum = wa + wb;
                            Actor_GetPos(first, &pa);
                            Actor_GetPos(second, &pb);
                            Vec3WA u;
                            Scale(u, dir, pen * wb / sum);
                            pa += u;
                            Vec3WA result;
                            Scale(result, dir, pen * wa / sum);
                            Scale(u, result, -1.0f);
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
                        Normalize(t, dir);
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
