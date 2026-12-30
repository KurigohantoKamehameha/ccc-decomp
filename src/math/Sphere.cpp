#include "game/sphere_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

inline void Sub(Vec3W &out, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy diff;
    Vfpu_Vec3Sub(&diff, &a, &b);
    out.x = diff.x;
    out.y = diff.y;
    out.z = diff.z;
}

int Sphere_GetOverlap(const Vec3Copy *from, const Vec3Copy *to, float radius0, float radius1, float *out)
{
    Vec3W diff, offset;
    Sub(diff, *from, *to);
    offset = diff;
    float distance = Vfpu_Sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    if (radius0 + radius1 < distance)
        return 0;
    *out = radius0 + radius1 - distance;
    return 1;
}

int Sphere_Overlaps(const Vec3Copy *from, const Vec3Copy *to, float radius0, float radius1)
{
    Vec3W diff, offset;
    Sub(diff, *from, *to);
    offset = diff;
    float distanceSq = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    if (radius0 * radius0 + radius1 * radius1 < distanceSq)
        return 0;
    return 1;
}
