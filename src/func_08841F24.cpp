extern "C" {
#include "game/actor.h"

struct __attribute__((aligned(16))) Direction {
    float x, y, z;
};

struct TurningUnit {
    Actor *actor;
    char pad04[0xBC];
    int elapsed, frames, target, mode;
    char padD0[0x10];
    float step;
};

int func_0884206C(TurningUnit *, int, Direction *);
void func_0884106C(TurningUnit *, Direction *);
const Direction *Actor_BackupPos(Actor *);
void Vfpu_Vec3Normalize(Direction *, const Direction *);
void Vfpu_Vec3Sub(Direction *, const Direction *, const Direction *);
float func_08919B6C(const Direction *, const Direction *);

static inline void Copy(Direction &out, const Direction &in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

void func_08841F24(TurningUnit *unit, int target, unsigned char track, int frames)
{
    Direction point, facing, normalized, current, desired;
    Direction first, delta, second;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    if (!func_0884206C(unit, target, &point)) return;
    unit->target = target;
    unit->mode = track ? 3 : 2;
    unit->elapsed = 0;
    unit->frames = frames;
    func_0884106C(unit, &facing);
    Vfpu_Vec3Normalize(&first, &facing);
    const Direction *start = &current;
    Copy(current, first);
    Vfpu_Vec3Sub(&delta, &point, Actor_BackupPos(unit->actor));
    Copy(desired, delta);
    Vfpu_Vec3Normalize(&second, &desired);
    Copy(normalized, second);
    desired = normalized;
    unit->step = func_08919B6C(&desired, start) / frames;
}
}
