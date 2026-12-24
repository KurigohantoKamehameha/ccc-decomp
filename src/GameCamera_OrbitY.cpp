#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

void GameCamera_OrbitY(GameCamera *orbit, float angle)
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
    Vec3_RotateY((Vec3 *)out, (Vec3 *)&offset, angle);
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
