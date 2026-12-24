extern "C" {
#include "game/actor.h"
#include "game/vec.h"
#include "game/battle_unit.h"
int BattleUnit_GetTurnTargetPos(BattleUnit *, int, Vec3A *);
void BattleUnit_GetForward(BattleUnit *, Vec3A *);
const Vec3A *Actor_BackupPos(Actor *);
void Vfpu_Vec3Normalize(Vec3A *, const Vec3A *);
void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *);
float Vec3_YawDiff(const Vec3A *, const Vec3A *);

static inline void Copy(Vec3A &out, const Vec3A &in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

void BattleUnit_StartTurn(BattleUnit *unit, int target, unsigned char track, int frames)
{
    Vec3A point, facing, normalized, current, desired;
    Vec3A first, delta, second;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    if (!BattleUnit_GetTurnTargetPos(unit, target, &point)) return;
    unit->turnTarget = target;
    unit->turnMode = track ? 3 : 2;
    unit->moveTime = 0;
    unit->moveLength = frames;
    BattleUnit_GetForward(unit, &facing);
    Vfpu_Vec3Normalize(&first, &facing);
    const Vec3A *start = &current;
    Copy(current, first);
    Vfpu_Vec3Sub(&delta, &point, Actor_BackupPos(unit->actor));
    Copy(desired, delta);
    Vfpu_Vec3Normalize(&second, &desired);
    Copy(normalized, second);
    desired = normalized;
    unit->turnStep = Vec3_YawDiff(&desired, start) / frames;
}
}
