#include "game/game_camera.h"

extern "C" void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
extern "C" void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *);

extern "C" void Vec3_RotateY(Vec3WA *, const Vec3WA *, float);

extern "C" void GameCamera_OrbitY(GameCamera *orbit, float angle)
{
    GameCamera *orbitValue = orbit;
    Vec3WA offset, center, rotated;
    Vec3WA *out = &rotated;
    Vec3WA delta, point, sum;
    Vfpu_Vec3Sub(&delta, &orbitValue->eye, &orbitValue->target);
    offset.x = delta.x;
    Vec3WA *result = &sum;
    offset.y = delta.y;
    offset.z = delta.z;
    Vec3_RotateY(out, &offset, angle);
    center.x = orbitValue->target.x;
    center.y = orbitValue->target.y;
    center.z = orbitValue->target.z;
    Vfpu_Vec3Add(result, out, (&center));
    point.x = sum.x;
    point.y = sum.y;
    point.z = sum.z;
    rotated = point;
    orbitValue->eye = rotated;
}
