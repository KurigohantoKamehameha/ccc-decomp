#include "game/battle_movement.h"
#include "game/vec.h"

extern "C" {

void Battle_GetBasePositions(Battle *, int, UnitPosition *, UnitPosition *);
void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const UnitPosition *);
void Battle_OffsetSupportPos(Battle *, const Vec3A *, UnitPosition *, int, int);

static inline void CopyOffset(Vec3A &out, const Vec3A &in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

void Battle_GetUnitPositions(Battle *battle, int mode, UnitPosition *positions)
{
    Vec3A first, origin1, second, origin2;
    Vec3A firstOffset, secondOffset, delta1, delta2;
    Battle_GetBasePositions(battle, mode, positions, positions + 1);
    positions[2] = positions[0];
    positions[3] = positions[1];
    origin1.x = 0.0f;
    origin1.y = 0.0f;
    origin1.z = 0.0f;
    Vfpu_Vec3Sub(&delta1, &origin1, positions);
    CopyOffset(first, delta1);
    CopyOffset(firstOffset, first);
    const Vec3A *firstStep = &firstOffset;
    origin2.x = 0.0f;
    origin2.y = 0.0f;
    origin2.z = 0.0f;
    Vfpu_Vec3Sub(&delta2, &origin2, positions + 1);
    CopyOffset(second, delta2);
    CopyOffset(secondOffset, second);
    const Vec3A *secondStep = &secondOffset;
    Battle_OffsetSupportPos(battle, firstStep, positions + 2, 0, 0);
    Battle_OffsetSupportPos(battle, secondStep, positions + 3, 1, 0);
}
}
