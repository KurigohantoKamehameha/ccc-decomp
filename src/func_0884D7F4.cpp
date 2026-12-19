#include "game/battle_movement.h"

extern "C" {
struct __attribute__((aligned(16))) Offset {
    float x, y, z;
};

void func_0884E400(Battle *, int, UnitPosition *, UnitPosition *);
void Vfpu_Vec3Sub(Offset *, const Offset *, const UnitPosition *);
void func_0884FB58(Battle *, const Offset *, UnitPosition *, int, int);

static inline void CopyOffset(Offset &out, const Offset &in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

void func_0884D7F4(Battle *battle, int mode, UnitPosition *positions)
{
    Offset first, origin1, second, origin2;
    Offset firstOffset, secondOffset, delta1, delta2;
    func_0884E400(battle, mode, positions, positions + 1);
    positions[2] = positions[0];
    positions[3] = positions[1];
    origin1.x = 0.0f;
    origin1.y = 0.0f;
    origin1.z = 0.0f;
    Vfpu_Vec3Sub(&delta1, &origin1, positions);
    CopyOffset(first, delta1);
    CopyOffset(firstOffset, first);
    const Offset *firstStep = &firstOffset;
    origin2.x = 0.0f;
    origin2.y = 0.0f;
    origin2.z = 0.0f;
    Vfpu_Vec3Sub(&delta2, &origin2, positions + 1);
    CopyOffset(second, delta2);
    CopyOffset(secondOffset, second);
    const Offset *secondStep = &secondOffset;
    func_0884FB58(battle, firstStep, positions + 2, 0, 0);
    func_0884FB58(battle, secondStep, positions + 3, 1, 0);
}
}
