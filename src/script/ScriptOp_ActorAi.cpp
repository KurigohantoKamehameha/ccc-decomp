#include "game/game_camera.h"
#include "game/dlist.h"
#include "game/actor.h"
#include "game/actor_ai_params.h"
#include "game/bg_field_funcs.h"
#include "game/camera_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/script_context.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/collision_data_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/design_data_funcs.h"
#include "game/actor_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"
#include "game/script_context_globals.h"
#include "game/actor_flag_groups.h"
#include "game/force_inline.h"

extern "C" int NavGrid_GetDistance(void *, Vec3WA *, Vec3WA *);
extern "C" int NavGrid_GetDirection(void *, Vec3WA *, Vec3WA *);
extern "C" void NavGrid_GetCellCenter(void *, Vec3WA *, Vec3WA *);
extern "C" void NavGrid_DirToVec(Vec3WA *, unsigned char);

inline void ScaleTo(Vec3WA &o, const Vec3WA &v, float f)
{
    const Vec3WA *pv = &v;
    Vec3A r;
    Vfpu_Vec3Scale(&r, pv, f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *pb = &b;
    Vec3A r;
    Vfpu_Vec3Add(&r, &a, pb);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void ProjP(Mat4A &m, const Vec3WA &v, Vec3WA &r)
{
    Vec4A o;
    Vec4A q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&o, &m, &q);
    if (o.w != 0.0f) {
        r.x = o.x / o.w;
        r.y = o.y / o.w;
        r.z = o.z / o.w;
    } else {
        r.x = o.x;
        r.y = o.y;
        r.z = o.z;
    }
}

inline void ScaleP(Vec3WA &out, const Vec3WA &v, float f)
{
    Vec3WA o;
    Vec3A r;
    Vfpu_Vec3Scale(&r, &v, f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    out = o;
}

inline bool Eq(const Vec3WA &a, const Vec3WA &b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

inline float ClampR(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v <= hi ? v : hi);
}

inline float Clamp3(const float &v)
{
    return ClampR(v, 0.0f, 3.0f);
}

inline float Length(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

#define A g_ScriptContext.actor
#define FAR 99999.0f

// Without the unused pointer the copy goes through registers.
FORCE_INLINE void SetNoTarget(Vec3WA &target, Vec3WA &none)
{
    Vec3WA *inMemory = &none;
    none.x = FAR;
    none.y = FAR;
    none.z = FAR;
    target = none;
}

inline void ScaleE(Vec3WA &o, const Vec3WA &v, float *&f)
{
    const Vec3WA *pv = &v;
    Vec3A r;
    Vfpu_Vec3Scale(&r, pv, *f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

FORCE_INLINE void TargetLeader(Script *script, Actor *pl, Vec3WA &p)
{
    if (pl->leader != 0) {
        Actor_GetPos(pl->leader, &p);
        pl->aiPos = p;
        script->res2 = script->res = 1;
    }
}

FORCE_INLINE void TargetPartner(Script *script, Actor *pl, Vec3WA &p)
{
    if (pl->partner != 0) {
        Actor_GetPos(pl->partner, &p);
        pl->aiPos = p;
        script->res2 = script->res = 1;
    }
}

FORCE_INLINE void TargetEnemyPartner(Script *script, Actor *pl, Vec3WA &p)
{
    Actor *actor = Actor_FindByKind((pl->group ^ 1) * 2);
    if (actor && actor->partner) {
        Actor_GetPos(actor->partner, &p);
        pl->aiPos = p;
        script->res2 = script->res = 1;
    }
}

FORCE_INLINE void TargetRandomPoint(Actor *pl, Vec3WA &p)
{
    Actor_GetPos(pl, &p);
    float angle = (float)(rand() % 360) * 0.017453292f;
    pl->aiPos.x = p.x + sinf(angle) * pl->homeRange;
    pl->aiPos.z = p.z + cosf(angle) * pl->homeRange;
}

FORCE_INLINE void GetPathDistance(Script *script, float *&distance)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&distance);
    float result = Actor_GetPathDistance(A, *distance);
    script->res2 = script->res = (int)(100.0f * result);
}

FORCE_INLINE void TestLeaderAiFlags(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    script->res2 = script->res = 0;
    if (A->leader != 0) {
        unsigned int v = A->leader->aiFlags & *a;
        script->res = v;
        script->res2 = v;
    }
}

FORCE_INLINE void TestPartnerAiFlags(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    script->res = 0;
    script->res2 = 0;
    if (A->partner != 0) {
        unsigned int v = A->partner->aiFlags & *a;
        script->res = v;
        script->res2 = v;
    }
}

FORCE_INLINE void TestEnemyFlags(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Actor *actor = Actor_FindByKind((A->group ^ 1) * 2);
    script->res = 0;
    script->res2 = 0;
    if (actor) {
        unsigned int v = actor->flags & *a;
        script->res = v;
        script->res2 = v;
    }
}

FORCE_INLINE void TestEnemyPartnerFlags(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Actor *actor = Actor_FindByKind((A->group ^ 1) * 2);
    script->res = 0;
    script->res2 = 0;
    if (actor && actor->partner) {
        unsigned int v = actor->partner->flags & *a;
        script->res = v;
        script->res2 = v;
    }
}

FORCE_INLINE void GetEnemyPathDistance(Script *script, float *&distance)
{
    Actor *actor = Actor_FindByKind((A->group ^ 1) * 2);
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&distance);
    float result = Actor_GetPathDistance(actor, *distance);
    script->res = (int)(result * 100.0f);
    script->res2 = (int)(result * 100.0f);
}

FORCE_INLINE void SteerTowardNextPoint(
    Script *script, Vec3WA &delta, Vec3WA &n, Vec3WA &e, Vec3WA &p, Vec3WA &t, Mat4A &m, float *&f)
{
    Vec3WA *pk_ad = &delta;
    Camera *camera = &g_Camera->camera;
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&f);
    Actor_GetPos(A, &p);
    t = A->pathGoal;
    vec_ops_a::Sub(delta, t, p);
    e = delta;
    e.y = 0.0f;
    vec_ops_a::Normalize(n, e);
    ScaleE(delta, n, f);
    e = delta;
    float ang = Camera_GetYaw((Camera *)camera);
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, ang);
    ProjP(m, e, e);
    A->stickX = e.x;
    A->stickY = -e.z;
}

FORCE_INLINE void ChooseNextPoint(Script *script, Vec3WA &p, Vec3WA &t, Vec3WA &c, Vec3WA &a0, Vec3WA &b0, Vec3WA &dir)
{
    Actor_GetPos(A, &p);
    t = A->aiPos;
    unsigned char navDir = NavGrid_GetDirection((void *)BgField_GetNavigation(), &p, &t);
    if (navDir) {
        int okFlag = 0;
        int dist = NavGrid_GetDistance((void *)BgField_GetNavigation(), &p, &t);
        if (dist < 2) {
            okFlag = 1;
        } else if (dist < 4) {
            void *w = BgField_GetCollisionList();
            a0 = p;
            b0 = t;
            a0.y = 0.6f + a0.y;
            b0.y += 0.6f;
            if (!CollisionGroup_RayCast((CollisionGroup *)w, &a0, &b0, 2, 0, 0, 0))
                okFlag = 1;
        }
        if (okFlag) {
            A->pathGoal = t;
        } else {
            NavGrid_GetCellCenter((void *)BgField_GetNavigation(), &p, &c);
            NavGrid_DirToVec(&dir, navDir);
            t = dir;
            ScaleP(t, t, 4.0f);
            Add(dir, t, c);
            A->pathGoal = dir;
        }
    } else {
        A->pathGoal = A->aiPos;
    }
    script->pc += 1;
}

FORCE_INLINE void IsWithinFacingArc(Script *script, float *&fa)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&fa);
    int result = Actor_IsWithinFacingArc(A, *fa);
    script->res = result;
    script->res2 = result;
}

FORCE_INLINE void IsTargetInView(Script *script, float *&fa)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&fa);
    int result = Actor_IsTargetInView(A, *fa);
    script->res2 = script->res = result;
}

FORCE_INLINE void IsInHomeRange(Script *script, Vec3WA &t, Vec3WA &p, Vec3WA &delta)
{
    Actor_GetPos(A, &p);
    vec_ops_a::Sub(t, A->spawnPos, p);
    delta = t;
    script->res2 = (Length(delta) > A->homeRange) ? (script->res = 0) : (script->res = 1);
    script->pc += 1;
}

FORCE_INLINE void SetPath(Script *script)
{
    Actor_SetPath(A, (const char *)(1 + script->pc));
    {
        int len;
        int *str_ = script->pc;
        len = strlen((const char *)(1 + str_)) + 1;
        script->pc = AFTER_STRING(str_, len, 1);
    }
}

FORCE_INLINE void SetSubStateByName(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipString(script);
    if (actor)
        Actor_SetAiSubState(actor, *a);
}

FORCE_INLINE void GetCellsToTarget(Script *script, int *&a, Vec3WA &p, Vec3WA &t)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Actor_GetPos(A, &p);
    t = A->aiPos;
    int result = NavGrid_GetDistance((void *)BgField_GetNavigation(), &p, &t) - *a;
    script->res2 = script->res = result;
}

FORCE_INLINE void HasReachedHome(Script *script, Vec3WA &t, Vec3WA &p, Vec3WA &delta)
{
    Actor_GetPos(A, &p);
    vec_ops_a::Sub(t, A->spawnPos, p);
    delta = t;
    script->res2 = (Length(delta) > A->arriveDistance) ? (script->res = 0) : (script->res = 1);
    script->pc += 1;
}

FORCE_INLINE void IsWithinFirstArc(Script *script)
{
    int result = Actor_IsWithinFacingArc(A, A->aiParams->facingArc);
    script->res = result;
    script->res2 = result;
    script->pc += 1;
}

FORCE_INLINE void GetFirstPathDistance(Script *script)
{
    float result = Actor_GetPathDistance(A, A->aiParams->pathRange);
    script->pc += 1;
    script->res = (int)(100.0f * result);
    script->res2 = (int)(result * 100.0f);
}

FORCE_INLINE void IsWithinSecondArc(Script *script)
{
    int result = Actor_IsWithinFacingArc(A, A->aiParams->facingArc2);
    script->res = result;
    script->res2 = result;
    script->pc += 1;
}

FORCE_INLINE void GetSecondPathDistance(Script *script)
{
    float result = Actor_GetPathDistance(A, A->aiParams->pathRange2);
    script->pc += 1;
    script->res = (int)(result * 100.0f);
    script->res2 = (int)(100.0f * result);
}

FORCE_INLINE void GetThirdPathDistance(Script *script)
{
    float result = Actor_GetPathDistance(A, A->aiParams->pathRange3);
    script->pc += 1;
    script->res2 = script->res = (int)(result * 100.0f);
}

FORCE_INLINE void HasReachedTarget(Script *script)
{
    script->res2 =
        (Actor_GetPathDistance(A, A->speed + 0.1f) < A->speed + 0.1f) ? (script->res = 1) : (script->res = 0);
    script->pc += 1;
}

FORCE_INLINE void RollPause(Script *script)
{
    int result = rand() % 100 + 1;
    ActorAiParams *ai = A->aiParams;
    if (result <= ai->pauseChance) {
        int hi = ai->pauseTimeMax;
        int lo = ai->pauseTimeMin;
        int ad = hi - lo;
        A->pauseTime = (lo + rand() % ad) * 0x100;
    }
    script->pc += 1;
}

FORCE_INLINE void IsTargetAtHome(Script *script, Vec3WA &t)
{
    vec_ops_a::Sub(t, A->spawnPos, A->aiPos);
    script->res2 = (Length(t) < A->arriveDistance) ? (script->res = 1) : (script->res = 0);
    script->pc += 1;
}

FORCE_INLINE void SetStateByName(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipString(script);
    if (actor)
        Actor_SetAiState(actor, *a);
}

FORCE_INLINE void TurnToTarget(Script *script, int *&k)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &k);
    Actor_TurnTowardPosition(A, &A->aiPos, *(float *)k);
}

FORCE_INLINE void IsMoveDone(Script *script)
{
    int result = Actor_IsMoveDone(A);
    script->res2 = script->res = result;
    script->pc += 1;
}

FORCE_INLINE void NextPatrolPoint(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    A->patrolPoint = A->patrolPoint + 1;
    if (*a <= A->patrolPoint)
        A->patrolPoint = 100;
}

FORCE_INLINE void IsInFourthPathRange(Script *script)
{
    float v = A->aiParams->pathRange4;
    script->res2 =
        (v != 0.0f && Actor_GetPathDistance(A, v) < A->aiParams->pathRange4) ? (script->res = 1) : (script->res = 0);
    script->pc += 1;
}

FORCE_INLINE void IsOnPath(Script *script)
{
    Actor *actor = A;
    script->res = 0;
    script->res2 = 0;
    if (actor) {
        int result = Actor_IsOnPath(actor);
        if (result) {
            script->res = 1;
            script->res2 = 1;
        }
    }
    script->pc += 1;
}

FORCE_INLINE void TargetEnemy(Script *script, Actor *pl, Vec3WA &p, Vec3WA &none)
{
    Actor *o = Actor_FindByKind((pl->group ^ 1) * 2);
    if (o) {
        Actor_GetPos(o, &p);
        pl->aiPos = p;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

FORCE_INLINE void TargetNearestTarget(Script *script, Actor *pl, Vec3WA &p, Vec3WA &none)
{
    if (pl->nearestTarget) {
        Actor_GetPos(pl->nearestTarget, &p);
        pl->aiPos = p;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

FORCE_INLINE void TargetNearestEnemyActor(
    Script *script, Actor *pl, Vec3WA &p, Vec3WA &otherPos, Vec3WA &t, Vec3WA &u, Vec3WA &none)
{
    ActorLink *node;
    float bestDist;
    Vec3WA *dst;
    bestDist = 99999.9f;
    Actor *best = 0;
    Actor_GetPos(pl, &p);
    ActorLink *head = &g_ActorMgr[1].node;
    Actor *self = pl;
    node = g_ActorMgr[1].node.next;
    dst = &self->aiPos;
    for (; node != head; node = node->next) {
        Actor *o = node->actor;
        float d;
        if (o->kind == 2)
            continue;
        if (o->kind == 3 || !Actor_IsTargetable(o, 0))
            continue;
        Actor_GetPos(o, &otherPos);
        int k = NavGrid_GetDistance((void *)BgField_GetNavigation(), &p, &otherPos);
        if (-1 == k || k < 4) {
            Vec3WA *pu = &u;
            vec_ops_a::Sub(u, p, otherPos);
            t = u;
            d = Length(t);
        } else
            d = (float)(k << 2);
        if (d > bestDist)
            continue;
        bestDist = d;
        best = o;
    }
    if (best) {
        Actor_GetPos(best, dst);
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(*dst, none);
    }
}

FORCE_INLINE void TargetNearestTreasure(Script *script, Actor *pl, Vec3WA &none)
{
    FieldObj *fieldObj = FieldObj_FindNearest(&A->position, 0x1000, 0x10020, 0);
    if (fieldObj) {
        pl->aiPos = fieldObj->position;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

FORCE_INLINE void TargetNearestObject8000000(Script *script, Actor *pl, Vec3WA &none)
{
    FieldObj *fieldObj = FieldObj_FindNearest(&A->position, 0x8000000, 0, 0);
    if (fieldObj) {
        pl->aiPos = fieldObj->position;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

FORCE_INLINE void TargetPatrolPoint(Script *script, Vec3WA &none)
{
    Vec3WA *marker = (Vec3WA *)DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), A->patrolPoint);
    if (marker) {
        A->aiPos = *marker;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(A->aiPos, none);
    }
}

FORCE_INLINE void TargetNearestObject10000000(Script *script, Actor *pl, Vec3WA &none)
{
    FieldObj *fieldObj = FieldObj_FindNearest(&A->position, 0x10000000, 0, 0);
    if (fieldObj) {
        pl->aiPos = fieldObj->position;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

FORCE_INLINE void TargetActorByName(Script *script, Vec3WA &p, Vec3WA &otherPos, Vec3WA &t, Vec3WA &u, Vec3WA &none)
{
    Actor *self = A;
    ActorLink *node;
    Actor *best = 0;
    float bestDist = 99999.9f;
    Actor_GetPos(self, &p);
    script->res2 = script->res = 0;
    for (node = g_ActorMgr[1].node.next; node != &g_ActorMgr[1].node; node = node->next) {
        Actor *o = node->actor;
        float d;
        if (strcmp(o->name, (char *)script->pc + 4) != 0 || !Actor_IsTargetable(o, 0))
            continue;
        Actor_GetPos(o, &otherPos);
        int k = NavGrid_GetDistance((void *)BgField_GetNavigation(), &p, &otherPos);
        if (k == -1 || k < 4) {
            Vec3WA *pu = &u;
            vec_ops_a::Sub(u, p, otherPos);
            t = u;
            d = Length(t);
        } else
            d = (float)(k << 2);
        if (d > bestDist)
            continue;
        bestDist = d;
        best = o;
    }
    if (best) {
        Actor_GetPos(best, &self->aiPos);
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(self->aiPos, none);
    }
    int len;
    script->pc = AFTER_STRING(script->pc, len = strlen((char *)script->pc + 4) + 1, 1);
}

int *ScriptOp_ActorAi(Script *script)
{
    int result;
    int *a;
    float *fa;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        float *distance;
        GetPathDistance(script, distance);
        break;
    }
    case 1:
        TestLeaderAiFlags(script, a);
        break;
    case 2:
        TestPartnerAiFlags(script, a);
        break;
    case 3:
        TestEnemyFlags(script, a);
        break;
    case 4:
        TestEnemyPartnerFlags(script, a);
        break;
    case 5:
        Actor_GetPos(A, &A->spawnPos);
        script->pc += 1;
        break;
    case 6:
        script->pc = Script_ReadOpOperand(script, script->pc, (int **)&fa);
        A->arriveDistance = *fa;
        break;
    case 7:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Actor_SetAiState(A, *a);
        break;
    case 8:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Actor_SetAiSubState(A, *a);
        break;
    case 9: {
        float *distance;
        GetEnemyPathDistance(script, distance);
        break;
    }
    case 10: {
        Vec3WA delta;
        Vec3WA n;
        Vec3WA e;
        Vec3WA p;
        Vec3WA t;
        Mat4A m;
        float *f;
        SteerTowardNextPoint(script, delta, n, e, p, t, m, f);
        break;
    }
    case 11: {
        float nearest;
        float reach;
        Actor *pl = A;
        Vec3WA p;
        script->res2 = script->res = 0;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        switch (*a) {
        case 0:
            TargetLeader(script, pl, p);
            break;
        case 1:
            TargetPartner(script, pl, p);
            break;
        case 2: {
            Vec3WA none;
            TargetEnemy(script, pl, p, none);
            break;
        }
        case 3:
            TargetEnemyPartner(script, pl, p);
            break;
        case 4:
            TargetRandomPoint(pl, p);
            break;
        case 5: {
            Vec3WA z;
            float angle;
            Mat4A m;
            Vec3WA delta;
            Vec3WA hit;
            Vec3WA t1;
            Vec3WA t2;
            Vec3WA t3;
            Vec3WA v;
            Vec3WA u;
            float reach;
            Vec3WA normal;
            Vec3WA *pt2;
            bool same;
            pt2 = &t2;
            Actor_GetPos(pl, &p);
            Vec3WA *pt3 = &t3;
            same = Eq(pl->spawnPos, p);
            if (same) {
                t1.x = 1.0f;
                t1.y = 0.0f;
                t1.z = 0.0f;
                delta = t1;
            } else {
                vec_ops_a::Sub(t2, pl->spawnPos, p);
                delta = t2;
                vec_ops_a::Normalize(t2, delta);
                delta = t2;
            }
            {
                angle = (float)(rand() % 360) * 0.017453292f;
                Vfpu_Mat4Identity(&m);
                sceVfpuMatrix4RotY(&m, &m, angle);
            }
            ProjP(m, delta, delta);
            delta.x = delta.x * Clamp3(pl->homeRange);
            delta.z = delta.z * Clamp3(pl->homeRange);
            pl->aiPos.x = pl->spawnPos.x + delta.x;
            pl->aiPos.y = pl->position.y;
            pl->aiPos.z = pl->spawnPos.z + delta.z;
            void *w = BgField_GetCollisionList();
            p.x = pl->aiPos.x;
            p.y = pl->aiPos.y + 2.0f;
            p.z = pl->aiPos.z;
            delta.x = pl->position.x;
            delta.y = pl->position.y + 2.0f;
            delta.z = pl->position.z;
            vec_ops_a::Sub(t3, p, delta);
            p = t3;
            vec_ops_a::Normalize(u, p);
            ScaleTo(v, u, 3.0f);
            Add(t3, delta, v);
            p = t3;
            pl->aiPos = p;
            reach = 0.1f + pl->settings->width;
            if (CollisionGroup_SphereCast((CollisionGroup *)w, &delta, reach, 2, 1, (Vec4A *)&hit, &normal, 0)) {
                pl->aiPos.x = hit.x + normal.x * reach;
                pl->aiPos.z = hit.z + normal.z * reach;
            } else if (CollisionGroup_RayCast((CollisionGroup *)w, &delta, &p, 2, (Vec4A *)&hit, &normal, 0)) {
                pl->aiPos.x = delta.x = hit.x + normal.x * reach;
                delta.z = pl->aiPos.z = hit.z + normal.z * reach;
            } else if (CollisionGroup_SphereCast((CollisionGroup *)w, &p, reach, 2, 1, (Vec4A *)&hit, &normal, 0)) {
                pl->aiPos.x = hit.x + normal.x * reach;
                pl->aiPos.z = hit.z + normal.z * reach;
            }
            pl->aiSavedPos = pl->aiPos;
            p.x = pl->aiPos.x;
            p.y = pl->aiPos.y + 100.0f;
            p.z = pl->aiPos.z;
            delta.x = pl->aiPos.x;
            delta.y = pl->aiPos.y - 100.0f;
            delta.z = pl->aiPos.z;
            if (CollisionData_RayCast(
                    (CollisionMesh *)BgField_GetCollision(), &p, &delta, 1, 1, (Vec4A *)&hit, 0, 0, 0)) {
                pl->aiSavedPos.y = hit.y;
                pl->aiPos.y = hit.y;
            }
            break;
        }
        case 6: {
            Vec3WA none;
            TargetNearestTarget(script, pl, p, none);
            break;
        }
        case 7:
            pl->aiPos = pl->spawnPos;
            break;
        case 8:
            pl->aiPos = pl->aiSavedPos;
            break;
        case 9: {
            Vec3WA otherPos;
            Vec3WA t;
            Vec3WA u;
            Vec3WA none;
            TargetNearestEnemyActor(script, pl, p, otherPos, t, u, none);
            break;
        }
        case 10: {
            Vec3WA none;
            TargetNearestTreasure(script, pl, none);
            break;
        }
        case 11: {
            Vec3WA none;
            TargetNearestObject8000000(script, pl, none);
            break;
        }
        case 12: {
            Vec3WA none;
            TargetPatrolPoint(script, none);
            break;
        }
        case 13: {
            void *w = (void *)BgField_GetDesign();
            float nearest = 99999.9f;
            int idx;
            Actor *actor = Actor_FindByKind((pl->group ^ 1) * 2);
            idx = 0;
            Vec3WA f;
            f.x = FAR;
            Vec3WA t;
            f.y = FAR;
            f.z = FAR;
            Vec3WA *otherPos = &actor->position;
            A->aiPos = f;
            for (idx = 0; idx < 30; idx++) {
                Vec3WA *marker = (Vec3WA *)DesignData_FindStartMarker((DesignData *)w, idx + 100);
                if (marker) {
                    int cells = NavGrid_GetDistance((void *)BgField_GetNavigation(), marker, otherPos);
                    float dist;
                    if (cells == -1 || cells < 4) {
                        Vec3WA u;
                        Vec3WA *pu = &u;
                        vec_ops_a::Sub(u, *marker, *otherPos);
                        t = u;
                        dist = Length(t);
                    } else {
                        dist = (float)(cells << 2);
                    }
                    if (dist < nearest) {
                        A->aiPos = *marker;
                        script->res2 = script->res = 1;
                        nearest = dist;
                    }
                }
            }
            break;
        }
        case 14: {
            void *w = (void *)BgField_GetDesign();
            nearest = -99999.9f;
            Actor *actor = Actor_FindByKind((pl->group ^ 1) * 2);
            int idx = 0;
            Vec3WA f;
            f.x = FAR;
            Vec3WA t;
            f.y = FAR;
            f.z = FAR;
            A->aiPos = f;
            Vec3WA *otherPos = &actor->position;
            for (idx = 0; idx < 30; idx++) {
                float dist;
                Vec3WA *marker = (Vec3WA *)DesignData_FindStartMarker((DesignData *)w, idx + 100);
                if (marker) {
                    Vec3WA u;
                    int cells = NavGrid_GetDistance((void *)BgField_GetNavigation(), marker, otherPos);
                    if (-1 == cells || cells < 4) {
                        Vec3WA *pu = &u;
                        vec_ops_a::Sub(u, *marker, *otherPos);
                        t = u;
                        dist = Length(t);
                    } else {
                        dist = (float)(cells << 2);
                    }
                    if (nearest < dist) {
                        A->aiPos = *marker;
                        script->res2 = script->res = 1;
                        nearest = dist;
                    }
                }
            }
            break;
        }
        case 15: {
            Vec3WA none;
            TargetNearestObject10000000(script, pl, none);
            break;
        }
        case 16: {
            Vec3WA t;
            Vec3WA *pk_t = &t;
            Vec3WA b;
            Vec3WA t3;
            Vec3WA *pk_t3 = &t3;
            Vec3WA v;
            Vec3WA u;
            Vec3WA hit;
            Vec3WA normal;
            Actor *actor = Actor_FindByKind(0);
            vec_ops_a::Sub(t, pl->position, actor->position);
            p = t;
            vec_ops_a::Normalize(t, p);
            p = t;
            p.x = p.x * 3.0f;
            p.z = 3.0f * p.z;
            pl->aiPos.x = pl->position.x + p.x;
            pl->aiPos.y = pl->position.y;
            pl->aiPos.z = pl->position.z + p.z;
            void *w = BgField_GetCollisionList();
            p.x = pl->aiPos.x;
            p.y = pl->aiPos.y + 2.0f;
            p.z = pl->aiPos.z;
            b.x = pl->position.x;
            b.y = 2.0f + pl->position.y;
            b.z = pl->position.z;
            vec_ops_a::Sub(t3, p, b);
            p = t3;
            vec_ops_a::Normalize(u, p);
            ScaleTo(v, u, 3.0f);
            Add(t3, b, v);
            p = t3;
            pl->aiPos = p;
            reach = 0.1f + pl->settings->width;
            if (CollisionGroup_SphereCast((CollisionGroup *)w, &b, reach, 2, 1, (Vec4A *)&hit, &normal, 0)) {
                pl->aiPos.x = hit.x + normal.x * reach;
                pl->aiPos.z = hit.z + normal.z * reach;
            } else if (CollisionGroup_RayCast((CollisionGroup *)w, &b, &p, 2, (Vec4A *)&hit, &normal, 0)) {
                b.x = pl->aiPos.x = hit.x + normal.x * reach;
                b.z = pl->aiPos.z = hit.z + normal.z * reach;
            } else if (CollisionGroup_SphereCast((CollisionGroup *)w, &p, reach, 2, 1, (Vec4A *)&hit, &normal, 0)) {
                pl->aiPos.x = hit.x + normal.x * reach;
                pl->aiPos.z = hit.z + normal.z * reach;
            }
            p.x = pl->aiPos.x;
            p.y = 100.0f + pl->aiPos.y;
            p.z = pl->aiPos.z;
            b.x = pl->aiPos.x;
            b.y = pl->aiPos.y - 100.0f;
            b.z = pl->aiPos.z;
            if (CollisionData_RayCast((CollisionMesh *)BgField_GetCollision(), &p, &b, 1, 1, (Vec4A *)&hit, 0, 0, 0))
                pl->aiPos.y = hit.y;
            break;
        }
        }
        break;
    }
    case 12: {
        Vec3WA p;
        Vec3WA t;
        Vec3WA c;
        Vec3WA a0;
        Vec3WA b0;
        Vec3WA dir;
        ChooseNextPoint(script, p, t, c, a0, b0, dir);
        break;
    }
    case 13:
        IsWithinFacingArc(script, fa);
        break;
    case 14:
        IsTargetInView(script, fa);
        break;
    case 15: {
        Vec3WA t;
        Vec3WA p;
        Vec3WA delta;
        IsInHomeRange(script, t, p, delta);
        break;
    }
    case 16:
        SetPath(script);
        break;
    case 17:
        Actor_FollowPath(A);
        script->pc += 1;
        break;
    case 18:
        SetSubStateByName(script, a);
        break;
    case 19: {
        Vec3WA p;
        Vec3WA t;
        GetCellsToTarget(script, a, p, t);
        break;
    }
    case 20: {
        Vec3WA t;
        Vec3WA p;
        Vec3WA delta;
        HasReachedHome(script, t, p, delta);
        break;
    }
    case 21:
        IsWithinFirstArc(script);
        break;
    case 22:
        GetFirstPathDistance(script);
        break;
    case 23:
        IsWithinSecondArc(script);
        break;
    case 24:
        GetSecondPathDistance(script);
        break;
    case 25:
        if (script->wait != 0) {
            script->timer = script->timer + script->owner->speed;
            if (script->timer < script->wait)
                return 0;
            script->timer = 0;
            script->wait = 0;
            Actor_StartTint(A, 2, -0xDFDF01, -0x69696A, 0x3C);
            script->pc += 1;
        } else {
            script->timer = 0;
            script->wait = A->aiParams->alertTime << 8;
            Actor_StartTint(A, 2, -0x69696A, -0xDFDF01, A->aiParams->alertTime + 1);
            if (script->wait)
                return 0;
            script->pc += 1;
        }
        break;
    case 26:
        GetThirdPathDistance(script);
        break;
    case 27:
        HasReachedTarget(script);
        break;
    case 28:
        Actor_ResetAiDash(A);
        script->pc += 1;
        break;
    case 29:
        RollPause(script);
        break;
    case 30: {
        Vec3WA t;
        IsTargetAtHome(script, t);
        break;
    }
    case 31:
        script->res2 = (A->pauseTime != 0) ? (script->res = 1) : (script->res = 0);
        script->pc += 1;
        break;
    case 32:
        SetStateByName(script, a);
        break;
    case 33: {
        int *k;
        TurnToTarget(script, k);
        break;
    }
    case 34:
        Actor_HaltMove(A);
        script->pc += 1;
        break;
    case 35:
        IsMoveDone(script);
        break;
    case 36:
        script->res2 = (A->firstLock != 0) ? (script->res = 0) : (script->res = 1);
        script->pc += 1;
        break;
    case 37: {
        result = A->aiCycleActive;
        script->pc += 1;
        script->res2 = script->res = result;
        break;
    }
    case 38:
        script->res2 = (A->secondLock != 0) ? (script->res = 0) : (script->res = 1);
        script->pc += 1;
        break;
    case 39:
        NextPatrolPoint(script, a);
        break;
    case 40:
        IsInFourthPathRange(script);
        break;
    case 41: {
        Vec3WA p;
        Vec3WA otherPos;
        Vec3WA t;
        Vec3WA u;
        Vec3WA none;
        TargetActorByName(script, p, otherPos, t, u, none);
        break;
    }
    case 42:
        IsOnPath(script);
        break;
    }
    return script->pc;
}
