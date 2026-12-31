#include "game/ref.h"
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
#include "game/collision.h"
#include "game/actor_kinds.h"

extern "C" int NavGrid_GetDistance(void *, Vec3WA *, Vec3WA *);
extern "C" int NavGrid_GetDirection(void *, Vec3WA *, Vec3WA *);
extern "C" void NavGrid_GetCellCenter(void *, Vec3WA *, Vec3WA *);
extern "C" void NavGrid_DirToVec(Vec3WA *, unsigned char);

inline void ScaleTo(Vec3WA &out, const Vec3WA &vector, float scale)
{
    const Vec3WA *inMemory = &vector;
    Vec3A scaled;
    Vfpu_Vec3Scale(&scaled, inMemory, scale);
    out.x = scaled.x;
    out.y = scaled.y;
    out.z = scaled.z;
}

inline void Add(Vec3WA &out, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *inMemory = &b;
    Vec3A sum;
    Vfpu_Vec3Add(&sum, &a, inMemory);
    out.x = sum.x;
    out.y = sum.y;
    out.z = sum.z;
}

inline void ProjP(Mat4A &m, const Vec3WA &point, Vec3WA &out)
{
    Vec4A projected;
    Vec4A homogeneous;
    homogeneous.x = point.x;
    homogeneous.y = point.y;
    homogeneous.z = point.z;
    homogeneous.w = 1.0f;
    Vfpu_Mat4TransformVec4(&projected, &m, &homogeneous);
    if (projected.w != 0.0f) {
        out.x = projected.x / projected.w;
        out.y = projected.y / projected.w;
        out.z = projected.z / projected.w;
    } else {
        out.x = projected.x;
        out.y = projected.y;
        out.z = projected.z;
    }
}

inline void ScaleP(Vec3WA &out, const Vec3WA &vector, float scale)
{
    Vec3WA copy;
    Vec3A scaled;
    Vfpu_Vec3Scale(&scaled, &vector, scale);
    copy.x = scaled.x;
    copy.y = scaled.y;
    copy.z = scaled.z;
    out = copy;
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

inline void ScaleE(Vec3WA &out, const Vec3WA &vector, float *&scale)
{
    const Vec3WA *inMemory = &vector;
    Vec3A scaled;
    Vfpu_Vec3Scale(&scaled, inMemory, *scale);
    out.x = scaled.x;
    out.y = scaled.y;
    out.z = scaled.z;
}

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void TargetLeader(Script *script, Actor *pl, Vec3WA &position)
{
    if (pl->leader != 0) {
        Actor_GetPos(pl->leader, &position);
        pl->aiPos = position;
        script->res2 = script->res = 1;
    }
}

FORCE_INLINE void TargetPartner(Script *script, Actor *pl, Vec3WA &position)
{
    if (pl->partner != 0) {
        Actor_GetPos(pl->partner, &position);
        pl->aiPos = position;
        script->res2 = script->res = 1;
    }
}

FORCE_INLINE void TargetEnemyPartner(Script *script, Actor *pl, Vec3WA &position)
{
    Actor *enemy = Actor_FindByKind((pl->group ^ 1) * 2);
    if (enemy && enemy->partner) {
        Actor_GetPos(enemy->partner, &position);
        pl->aiPos = position;
        script->res2 = script->res = 1;
    }
}

FORCE_INLINE void TargetRandomPoint(Actor *pl, Vec3WA &position)
{
    Actor_GetPos(pl, &position);
    float angle = (float)(rand() % 360) * 0.017453292f;
    pl->aiPos.x = position.x + sinf(angle) * pl->homeRange;
    pl->aiPos.z = position.z + cosf(angle) * pl->homeRange;
}

FORCE_INLINE void GetPathDistance(Script *script, float *&radius)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&radius);
    float result = Actor_GetPathDistance(A, *radius);
    script->res2 = script->res = (int)(100.0f * result);
}

FORCE_INLINE void TestLeaderAiFlags(Script *script, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &flags);
    script->res2 = script->res = 0;
    if (A->leader != 0) {
        SetResult(script, A->leader->aiFlags & *flags);
    }
}

FORCE_INLINE void TestPartnerAiFlags(Script *script, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &flags);
    script->res = 0;
    script->res2 = 0;
    if (A->partner != 0) {
        SetResult(script, A->partner->aiFlags & *flags);
    }
}

FORCE_INLINE void TestEnemyFlags(Script *script, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &flags);
    Actor *enemy = Actor_FindByKind((A->group ^ 1) * 2);
    script->res = 0;
    script->res2 = 0;
    if (enemy) {
        SetResult(script, enemy->flags & *flags);
    }
}

FORCE_INLINE void TestEnemyPartnerFlags(Script *script, int *&flags)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &flags);
    Actor *enemy = Actor_FindByKind((A->group ^ 1) * 2);
    script->res = 0;
    script->res2 = 0;
    if (enemy && enemy->partner) {
        SetResult(script, enemy->partner->flags & *flags);
    }
}

FORCE_INLINE void GetEnemyPathDistance(Script *script, float *&radius)
{
    Actor *enemy = Actor_FindByKind((A->group ^ 1) * 2);
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&radius);
    float result = Actor_GetPathDistance(enemy, *radius);
    script->res = (int)(result * 100.0f);
    script->res2 = (int)(result * 100.0f);
}

FORCE_INLINE void SteerTowardNextPoint(Script *script, Vec3WA &delta, Vec3WA &direction, Vec3WA &stick,
    Vec3WA &position, Vec3WA &goal, Mat4A &turn, float *&speed)
{
    Vec3WA *inMemory = &delta;
    Camera *camera = &g_Camera->camera;
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&speed);
    Actor_GetPos(A, &position);
    goal = A->pathGoal;
    vec_ops_a::Sub(delta, goal, position);
    stick = delta;
    stick.y = 0.0f;
    vec_ops_a::Normalize(direction, stick);
    ScaleE(delta, direction, speed);
    stick = delta;
    float yaw = Camera_GetYaw((Camera *)camera);
    Vfpu_Mat4Identity(&turn);
    sceVfpuMatrix4RotY(&turn, &turn, yaw);
    ProjP(turn, stick, stick);
    A->stickX = stick.x;
    A->stickY = -stick.z;
}

FORCE_INLINE void ChooseNextPoint(
    Script *script, Vec3WA &position, Vec3WA &target, Vec3WA &cellCenter, Vec3WA &from, Vec3WA &to, Vec3WA &step)
{
    Actor_GetPos(A, &position);
    target = A->aiPos;
    unsigned char navDir = NavGrid_GetDirection((void *)BgField_GetNavigation(), &position, &target);
    if (navDir) {
        int straight = 0;
        int cells = NavGrid_GetDistance((void *)BgField_GetNavigation(), &position, &target);
        if (cells < 2) {
            straight = 1;
        } else if (cells < 4) {
            void *walls = BgField_GetCollisionList();
            from = position;
            to = target;
            from.y = 0.6f + from.y;
            to.y += 0.6f;
            if (!CollisionGroup_RayCast((CollisionGroup *)walls, &from, &to, COLLISION_WALL, 0, 0, 0))
                straight = 1;
        }
        if (straight) {
            A->pathGoal = target;
        } else {
            NavGrid_GetCellCenter((void *)BgField_GetNavigation(), &position, &cellCenter);
            NavGrid_DirToVec(&step, navDir);
            target = step;
            ScaleP(target, target, 4.0f);
            Add(step, target, cellCenter);
            A->pathGoal = step;
        }
    } else {
        A->pathGoal = A->aiPos;
    }
    script->pc += 1;
}

FORCE_INLINE void IsWithinFacingArc(Script *script, float *&arc)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&arc);
    int result = Actor_IsWithinFacingArc(A, *arc);
    script->res = result;
    script->res2 = result;
}

FORCE_INLINE void IsTargetInView(Script *script, float *&fov)
{
    script->pc = Script_ReadOpOperand(script, script->pc, (int **)&fov);
    int result = Actor_IsTargetInView(A, *fov);
    script->res2 = script->res = result;
}

FORCE_INLINE void IsInHomeRange(Script *script, Vec3WA &difference, Vec3WA &position, Vec3WA &toHome)
{
    Actor_GetPos(A, &position);
    vec_ops_a::Sub(difference, A->spawnPos, position);
    toHome = difference;
    script->res2 = (Length(toHome) > A->homeRange) ? (script->res = 0) : (script->res = 1);
    script->pc += 1;
}

FORCE_INLINE void SetPath(Script *script)
{
    Actor_SetPath(A, (const char *)(1 + script->pc));
    {
        int size;
        int *start = script->pc;
        size = strlen((const char *)(1 + start)) + 1;
        script->pc = AFTER_STRING(start, size, 1);
    }
}

FORCE_INLINE void SetSubStateByName(Script *script, int *&subState)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &subState);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipString(script);
    if (actor)
        Actor_SetAiSubState(actor, *subState);
}

FORCE_INLINE void GetCellsToTarget(Script *script, int *&offset, Vec3WA &position, Vec3WA &target)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &offset);
    Actor_GetPos(A, &position);
    target = A->aiPos;
    int result = NavGrid_GetDistance((void *)BgField_GetNavigation(), &position, &target) - *offset;
    script->res2 = script->res = result;
}

FORCE_INLINE void HasReachedHome(Script *script, Vec3WA &difference, Vec3WA &position, Vec3WA &toHome)
{
    Actor_GetPos(A, &position);
    vec_ops_a::Sub(difference, A->spawnPos, position);
    toHome = difference;
    script->res2 = (Length(toHome) > A->arriveDistance) ? (script->res = 0) : (script->res = 1);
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
    int roll = rand() % 100 + 1;
    ActorAiParams *ai = A->aiParams;
    if (roll <= ai->pauseChance) {
        int max = ai->pauseTimeMax;
        int min = ai->pauseTimeMin;
        int span = max - min;
        A->pauseTime = (min + rand() % span) * 0x100;
    }
    script->pc += 1;
}

FORCE_INLINE void IsTargetAtHome(Script *script, Vec3WA &toHome)
{
    vec_ops_a::Sub(toHome, A->spawnPos, A->aiPos);
    script->res2 = (Length(toHome) < A->arriveDistance) ? (script->res = 1) : (script->res = 0);
    script->pc += 1;
}

FORCE_INLINE void SetStateByName(Script *script, int *&state)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &state);
    Actor *actor = Actor_FindByName((const char *)script->pc);
    SkipString(script);
    if (actor)
        Actor_SetAiState(actor, *state);
}

FORCE_INLINE void TurnToTarget(Script *script, int *&turnSpeed)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &turnSpeed);
    Actor_TurnTowardPosition(A, &A->aiPos, *(float *)turnSpeed);
}

FORCE_INLINE void IsMoveDone(Script *script)
{
    int result = Actor_IsMoveDone(A);
    script->res2 = script->res = result;
    script->pc += 1;
}

FORCE_INLINE void NextPatrolPoint(Script *script, int *&end)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &end);
    A->patrolPoint = A->patrolPoint + 1;
    if (*end <= A->patrolPoint)
        A->patrolPoint = 100;
}

FORCE_INLINE void IsInFourthPathRange(Script *script)
{
    float range = A->aiParams->pathRange4;
    script->res2 = (range != 0.0f && Actor_GetPathDistance(A, range) < A->aiParams->pathRange4) ? (script->res = 1)
                                                                                                : (script->res = 0);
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

FORCE_INLINE void TargetEnemy(Script *script, Actor *pl, Vec3WA &position, Vec3WA &none)
{
    Actor *enemy = Actor_FindByKind((pl->group ^ 1) * 2);
    if (enemy) {
        Actor_GetPos(enemy, &position);
        pl->aiPos = position;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

FORCE_INLINE void TargetNearestTarget(Script *script, Actor *pl, Vec3WA &position, Vec3WA &none)
{
    if (pl->nearestTarget) {
        Actor_GetPos(pl->nearestTarget, &position);
        pl->aiPos = position;
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(pl->aiPos, none);
    }
}

// Close by, the straight line is more exact than counting cells of 4 units.
FORCE_INLINE float GetWalkDistance(Vec3WA *from, Vec3WA *to, Vec3WA &delta, Vec3WA &line)
{
    int cells = NavGrid_GetDistance((void *)BgField_GetNavigation(), from, to);
    float distance;
    if (cells == -1 || cells < 4) {
        Vec3WA *inMemory = &delta;
        vec_ops_a::Sub(delta, *from, *to);
        line = delta;
        distance = Length(line);
    } else {
        distance = (float)(cells << 2);
    }
    return distance;
}

FORCE_INLINE void TargetNearestEnemyActor(
    Script *script, Actor *pl, Vec3WA &position, Vec3WA &otherPos, Vec3WA &line, Vec3WA &delta, Vec3WA &none)
{
    ActorLink *node;
    float bestDistance;
    Vec3WA *target;
    bestDistance = 99999.9f;
    Actor *best = 0;
    Actor_GetPos(pl, &position);
    ActorLink *head = &g_ActorMgr[1].node;
    Actor *self = pl;
    node = g_ActorMgr[1].node.next;
    target = &self->aiPos;
    for (; node != head; node = node->next) {
        Actor *actor = node->actor;
        float distance;
        if (actor->kind == ACTOR_KIND_RIVAL_MASTER)
            continue;
        if (actor->kind == ACTOR_KIND_RIVAL_SERVANT || !Actor_IsTargetable(actor, 0))
            continue;
        Actor_GetPos(actor, &otherPos);
        distance = GetWalkDistance(&position, &otherPos, delta, line);
        if (distance > bestDistance)
            continue;
        bestDistance = distance;
        best = actor;
    }
    if (best) {
        Actor_GetPos(best, target);
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(*target, none);
    }
}

FORCE_INLINE void TargetNearestTreasure(Script *script, Actor *pl, Vec3WA &none)
{
    FieldObj *fieldObj = FieldObj_FindNearest(&A->position, FIELD_OBJ_TREASURE, FIELD_OBJ_USED | FIELD_OBJ_DISABLED, 0);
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

FORCE_INLINE void TargetActorByName(
    Script *script, Vec3WA &position, Vec3WA &otherPos, Vec3WA &line, Vec3WA &delta, Vec3WA &none)
{
    Actor *self = A;
    ActorLink *node;
    Actor *best = 0;
    float bestDistance = 99999.9f;
    Actor_GetPos(self, &position);
    script->res2 = script->res = 0;
    for (node = g_ActorMgr[1].node.next; node != &g_ActorMgr[1].node; node = node->next) {
        Actor *actor = node->actor;
        float distance;
        if (strcmp(actor->name, (char *)script->pc + 4) != 0 || !Actor_IsTargetable(actor, 0))
            continue;
        Actor_GetPos(actor, &otherPos);
        distance = GetWalkDistance(&position, &otherPos, delta, line);
        if (distance > bestDistance)
            continue;
        bestDistance = distance;
        best = actor;
    }
    if (best) {
        Actor_GetPos(best, &self->aiPos);
        script->res2 = script->res = 1;
    } else {
        SetNoTarget(self->aiPos, none);
    }
    int size;
    script->pc = AFTER_STRING(script->pc, size = strlen((char *)script->pc + 4) + 1, 1);
}

FORCE_INLINE void KeepOutOfWalls(
    Actor *pl, CollisionGroup *walls, float reach, Vec3WA &from, Vec3WA &to, Vec3WA &hit, Vec3WA &normal)
{
    if (CollisionGroup_SphereCast(walls, &from, reach, COLLISION_WALL, 1, (Vec4A *)&hit, &normal, 0)) {
        pl->aiPos.x = hit.x + normal.x * reach;
        pl->aiPos.z = hit.z + normal.z * reach;
    } else if (CollisionGroup_RayCast(walls, &from, &to, COLLISION_WALL, (Vec4A *)&hit, &normal, 0)) {
        pl->aiPos.x = from.x = hit.x + normal.x * reach;
        from.z = pl->aiPos.z = hit.z + normal.z * reach;
    } else if (CollisionGroup_SphereCast(walls, &to, reach, COLLISION_WALL, 1, (Vec4A *)&hit, &normal, 0)) {
        pl->aiPos.x = hit.x + normal.x * reach;
        pl->aiPos.z = hit.z + normal.z * reach;
    }
}

// At eye level, so that low steps are no walls.
FORCE_INLINE void LimitWalk(Actor *pl, Vec3WA &to, Vec3WA &from, Vec3WA &delta, Vec3WA &direction, Vec3WA &walk)
{
    to.x = pl->aiPos.x;
    to.y = pl->aiPos.y + 2.0f;
    to.z = pl->aiPos.z;
    from.x = pl->position.x;
    from.y = pl->position.y + 2.0f;
    from.z = pl->position.z;
    vec_ops_a::Sub(delta, to, from);
    to = delta;
    vec_ops_a::Normalize(direction, to);
    ScaleTo(walk, direction, 3.0f);
    Add(delta, from, walk);
    to = delta;
    pl->aiPos = to;
}

FORCE_INLINE void SetFloorProbe(Actor *pl, Vec3WA &top, Vec3WA &bottom)
{
    top.x = pl->aiPos.x;
    top.y = pl->aiPos.y + 100.0f;
    top.z = pl->aiPos.z;
    bottom.x = pl->aiPos.x;
    bottom.y = pl->aiPos.y - 100.0f;
    bottom.z = pl->aiPos.z;
}

FORCE_INLINE void PickPointNearHome(
    Actor *pl, Vec3WA &position, Vec3WA &delta, Mat4A &turn, Vec3WA &forward, Vec3WA &toHome)
{
    Vec3WA *inMemory = &toHome;
    Actor_GetPos(pl, &position);
    bool atHome = Eq(pl->spawnPos, position);
    if (atHome) {
        forward.x = 1.0f;
        forward.y = 0.0f;
        forward.z = 0.0f;
        delta = forward;
    } else {
        vec_ops_a::Sub(toHome, pl->spawnPos, position);
        delta = toHome;
        vec_ops_a::Normalize(toHome, delta);
        delta = toHome;
    }
    float angle = (float)(rand() % 360) * 0.017453292f;
    Vfpu_Mat4Identity(&turn);
    sceVfpuMatrix4RotY(&turn, &turn, angle);
    ProjP(turn, delta, delta);
    delta.x = delta.x * Clamp3(pl->homeRange);
    delta.z = delta.z * Clamp3(pl->homeRange);
    pl->aiPos.x = pl->spawnPos.x + delta.x;
    pl->aiPos.y = pl->position.y;
    pl->aiPos.z = pl->spawnPos.z + delta.z;
}

FORCE_INLINE void PickPointThatWay(Actor *pl, Vec3WA &p, Vec3WA &away)
{
    Vec3WA *inMemory = &away;
    p = away;
    vec_ops_a::Normalize(away, p);
    p = away;
    p.x = p.x * 3.0f;
    p.z = 3.0f * p.z;
    pl->aiPos.x = pl->position.x + p.x;
    pl->aiPos.y = pl->position.y;
    pl->aiPos.z = pl->position.z + p.z;
}

// Operands and vectors stay in the case: as locals of the helpers they change the stack order.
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
        Vec3WA direction;
        Vec3WA stick;
        Vec3WA position;
        Vec3WA goal;
        Mat4A turn;
        float *speed;
        SteerTowardNextPoint(script, delta, direction, stick, position, goal, turn, speed);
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
            Vec3WA unused;
            Mat4A turn;
            Vec3WA delta;
            Vec3WA hit;
            Vec3WA forward;
            Vec3WA toHome;
            Vec3WA step;
            Vec3WA walk;
            Vec3WA direction;
            Vec3WA normal;
            float reach;
            Vec3WA *inMemory = &step;
            PickPointNearHome(pl, p, delta, turn, forward, toHome);
            CollisionGroup *walls = (CollisionGroup *)BgField_GetCollisionList();
            LimitWalk(pl, p, delta, step, direction, walk);
            reach = 0.1f + pl->settings->width;
            KeepOutOfWalls(pl, walls, reach, delta, p, hit, normal);
            pl->aiSavedPos = pl->aiPos;
            SetFloorProbe(pl, p, delta);
            if (CollisionData_RayCast(
                    (CollisionMesh *)BgField_GetCollision(), &p, &delta, COLLISION_FLOOR, 1, (Vec4A *)&hit, 0, 0, 0)) {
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
            Vec3WA line;
            Vec3WA delta;
            Vec3WA none;
            TargetNearestEnemyActor(script, pl, p, otherPos, line, delta, none);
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
            void *design = (void *)BgField_GetDesign();
            float nearest = 99999.9f;
            int idx;
            Actor *enemy = Actor_FindByKind((pl->group ^ 1) * 2);
            idx = 0;
            Vec3WA none;
            none.x = FAR;
            Vec3WA line;
            none.y = FAR;
            none.z = FAR;
            Vec3WA *enemyPosition = &enemy->position;
            A->aiPos = none;
            for (idx = 0; idx < 30; idx++) {
                Vec3WA *marker = (Vec3WA *)DesignData_FindStartMarker((DesignData *)design, idx + 100);
                if (marker) {
                    Vec3WA delta;
                    float distance = GetWalkDistance(marker, enemyPosition, delta, line);
                    if (distance < nearest) {
                        A->aiPos = *marker;
                        script->res2 = script->res = 1;
                        nearest = distance;
                    }
                }
            }
            break;
        }
        case 14: {
            void *design = (void *)BgField_GetDesign();
            nearest = -99999.9f;
            Actor *enemy = Actor_FindByKind((pl->group ^ 1) * 2);
            int idx = 0;
            Vec3WA none;
            none.x = FAR;
            Vec3WA line;
            none.y = FAR;
            none.z = FAR;
            A->aiPos = none;
            Vec3WA *enemyPosition = &enemy->position;
            for (idx = 0; idx < 30; idx++) {
                float distance;
                Vec3WA *marker = (Vec3WA *)DesignData_FindStartMarker((DesignData *)design, idx + 100);
                if (marker) {
                    Vec3WA delta;
                    distance = GetWalkDistance(marker, enemyPosition, delta, line);
                    if (nearest < distance) {
                        A->aiPos = *marker;
                        script->res2 = script->res = 1;
                        nearest = distance;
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
            Vec3WA away;
            Vec3WA from;
            Vec3WA step;
            Vec3WA walk;
            Vec3WA direction;
            Vec3WA hit;
            Vec3WA normal;
            Vec3WA *inMemory = &step;
            Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
            vec_ops_a::Sub(away, pl->position, player->position);
            PickPointThatWay(pl, p, away);
            CollisionGroup *walls = (CollisionGroup *)BgField_GetCollisionList();
            LimitWalk(pl, p, from, step, direction, walk);
            reach = 0.1f + pl->settings->width;
            KeepOutOfWalls(pl, walls, reach, from, p, hit, normal);
            SetFloorProbe(pl, p, from);
            if (CollisionData_RayCast(
                    (CollisionMesh *)BgField_GetCollision(), &p, &from, COLLISION_FLOOR, 1, (Vec4A *)&hit, 0, 0, 0))
                pl->aiPos.y = hit.y;
            break;
        }
        }
        break;
    }
    case 12: {
        Vec3WA position;
        Vec3WA target;
        Vec3WA cellCenter;
        Vec3WA from;
        Vec3WA to;
        Vec3WA step;
        ChooseNextPoint(script, position, target, cellCenter, from, to, step);
        break;
    }
    case 13:
        IsWithinFacingArc(script, fa);
        break;
    case 14:
        IsTargetInView(script, fa);
        break;
    case 15: {
        Vec3WA difference;
        Vec3WA position;
        Vec3WA toHome;
        IsInHomeRange(script, difference, position, toHome);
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
        Vec3WA position;
        Vec3WA target;
        GetCellsToTarget(script, a, position, target);
        break;
    }
    case 20: {
        Vec3WA difference;
        Vec3WA position;
        Vec3WA toHome;
        HasReachedHome(script, difference, position, toHome);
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
        Vec3WA toHome;
        IsTargetAtHome(script, toHome);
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
        int *turnSpeed;
        TurnToTarget(script, turnSpeed);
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
        Vec3WA position;
        Vec3WA otherPos;
        Vec3WA line;
        Vec3WA delta;
        Vec3WA none;
        TargetActorByName(script, position, otherPos, line, delta, none);
        break;
    }
    case 42:
        IsOnPath(script);
        break;
    }
    return script->pc;
}
