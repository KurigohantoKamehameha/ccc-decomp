extern "C" {
#include "game/actor.h"
#include "game/vec.h"

struct TurningUnit {
    Actor *actor;
    char pad04[0xBC];
    int elapsed, frames, target, mode;
    char padD0[0x10];
    float step;
};

int BattleUnit_GetTurnTargetPos(TurningUnit *, int, Vec3A *);
void BattleUnit_GetForward(TurningUnit *, Vec3A *);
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

void BattleUnit_StartTurn(TurningUnit *unit, int target, unsigned char track, int frames)
{
    Vec3A point, facing, normalized, current, desired;
    Vec3A first, delta, second;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    if (!BattleUnit_GetTurnTargetPos(unit, target, &point)) return;
    unit->target = target;
    unit->mode = track ? 3 : 2;
    unit->elapsed = 0;
    unit->frames = frames;
    BattleUnit_GetForward(unit, &facing);
    Vfpu_Vec3Normalize(&first, &facing);
    const Vec3A *start = &current;
    Copy(current, first);
    Vfpu_Vec3Sub(&delta, &point, Actor_BackupPos(unit->actor));
    Copy(desired, delta);
    Vfpu_Vec3Normalize(&second, &desired);
    Copy(normalized, second);
    desired = normalized;
    unit->step = Vec3_YawDiff(&desired, start) / frames;
}
}
