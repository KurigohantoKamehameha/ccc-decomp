#include "game/vec.h"
#include "game/game_camera.h"

extern "C" {
extern void Vfpu_Vec3Scale(Vec3A *, const Vec3A *, float);
extern void Vfpu_Vec3Add(Vec3A *, const Vec3A *, const Vec3A *);

static inline void CopyXYZ(Vec3A *to, const Vec3A *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void GameCamera_Dolly(GameCamera *orbit, const Vec3A *direction, float distance)
{
    Vec3A position, offset, point, center;
    Vec3A pointStep, pointSum, centerStep, centerSum;
    Vfpu_Vec3Scale(&pointStep, direction, distance);
    CopyXYZ(&offset, &pointStep);
    Vec3A *offsetPtr = &offset;
    Vfpu_Vec3Add(&pointSum, ((Vec3A *)&orbit->eye), offsetPtr);
    CopyXYZ(&position, &pointSum);
    point = position;
    Vfpu_Vec3Scale(&centerStep, direction, distance);
    CopyXYZ(&offset, &centerStep);
    Vfpu_Vec3Add(&centerSum, ((Vec3A *)&orbit->target), &offset);
    CopyXYZ(&position, &centerSum);
    center = position;
    (*(Vec3A *)&orbit->eye) = point;
    (*(Vec3A *)&orbit->target) = center;
}
}
