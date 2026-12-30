#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/angle_funcs.h"

using namespace vec_ops_copy;

void Vec3_RotateX(Vec3 *out, Vec3 *vector, float angle)
{
    out->x = vector->x;
    out->y = vector->y * Vfpu_Cosf(angle) - vector->z * Vfpu_Sinf(angle);
    out->z = vector->y * Vfpu_Sinf(angle) + vector->z * Vfpu_Cosf(angle);
}

void Vec3_RotateY(Vec3 *out, Vec3 *vector, float angle)
{
    out->x = vector->x * Vfpu_Cosf(angle) + vector->z * Vfpu_Sinf(angle);
    out->y = vector->y;
    out->z = vector->z * Vfpu_Cosf(angle) - vector->x * Vfpu_Sinf(angle);
}

void Vec3_RotateAxis(Vec3W *out, Vec3W *vector, Vec3W *axis, float angle)
{
    Vec4 axis4;
    Vec4 quat;
    Vec4 inverse;
    Vec4 rotated;
    Vec3W dir;
    float length;
    axis4.w = 0.0f;
    axis4.x = axis->x;
    axis4.y = axis->y;
    axis4.z = axis->z;
    Vfpu_QuatFromAxisAngle(&quat, &axis4, angle);
    Vfpu_QuatConjugate(&inverse, &quat);
    length = Vfpu_Sqrtf(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    Normalize(dir, *vector);
    rotated.x = dir.x;
    rotated.y = dir.y;
    rotated.z = dir.z;
    rotated.w = 0.0f;
    Vfpu_QuatMul(&rotated, &inverse, &rotated);
    Vfpu_QuatMul(&rotated, &rotated, &quat);
    out->x = rotated.x * length;
    out->y = rotated.y * length;
    out->z = rotated.z * length;
}

float Vec3_GetPitch(Vec3 *vector)
{
    return sceVfpuScalarAtan2(-vector->y, Vfpu_Sqrtf(vector->x * vector->x + vector->z * vector->z));
}

float Vec3_GetYaw(Vec3 *vector)
{
    return sceVfpuScalarAtan2(vector->x, vector->z);
}

float Vec3_PitchDiff(Vec3WA *from, Vec3WA *to)
{
    float pitch = Vec3_GetPitch((Vec3 *)from);
    return Angle_AbsDiffRad(pitch, Vec3_GetPitch((Vec3 *)to));
}

float Vec3_YawDiff(const void *from, const void *to)
{
    float yaw = Vec3_GetYaw((Vec3 *)from);
    return Angle_AbsDiffRad(yaw, Vec3_GetYaw((Vec3 *)to));
}

void Vec3_NormalizeXZ(const Vec3 *vector, Vec3 *out)
{
    float scale = Vfpu_Sqrtf(vector->x * vector->x + vector->z * vector->z);
    if (scale != 0.0f)
        scale = 1.0f / scale;
    float x = vector->x * scale;
    float z = vector->z * scale;
    out->y = 0.0f;
    out->x = x;
    out->z = z;
}

struct V {
    float x, y, z, w;

    V() {}

    V(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}

    V(const V &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

void Vec3_GetNormalizedXZ(void *outArg, const void *inArg)
{
    V *out = (V *)outArg;
    V *in = (V *)inArg;
    float scale = Vfpu_Sqrtf(in->x * in->x + in->z * in->z);
    if (scale != 0.0f)
        scale = 1.0f / scale;
    *out = V(in->x * scale, 0.0f, in->z * scale, 0.0f);
}

Vec3 *Vec3_Transform(Vec3 *out, Mat4 *matrix, Vec3 *vector)
{
    struct Vec4 result, point;
    point.x = vector->x;
    point.y = vector->y;
    point.z = vector->z;
    point.w = 1.0f;
    Vfpu_Mat4TransformVec4(&result, matrix, &point);
    if (result.w != 0.0f) {
        out->x = result.x / result.w;
        out->y = result.y / result.w;
        out->z = result.z / result.w;
    } else {
        out->x = result.x;
        out->y = result.y;
        out->z = result.z;
    }
    return out;
}

float Vec3_LengthSq(Vec3 *pos)
{
    return (((pos->x * pos->x) + (pos->y * pos->y)) + (pos->z * pos->z));
}

float Vec3_Distance(Vec3 *from, Vec3 *to)
{
    return Vfpu_Sqrtf(Vec3_DistanceSq(from, to));
}

float Vec3_DistanceSq(Vec3 *from, Vec3 *to)
{
    struct Vec3 delta;
    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    return Vec3_LengthSq(&delta);
}

Vec3 *Vec3_Set(Vec3 *vector, float x, float y, float z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    return vector;
}

void *Vec3_Copy(Vec3 *to, Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    return to;
}

struct T {
    float a, b, c;
    int d;
};

void *Vec3_CopyIfSet(void *dst, const void *src)
{
    if (src)
        *((T *)dst) = *((const T *)src);
    return dst;
}

void Vec3_Scale(const void *vec, Vec3 *out, float factor)
{
    Vec4 scaled;
    Vec4 *result;
    Vfpu_Vec3Scale(&scaled, vec, factor);
    result = &scaled;
    out->x = scaled.x;
    out->y = result->y;
    out->z = result->z;
}

void Vec3_Add(const void *first, Vec3 *out, void *second)
{
    Vec4 sum;
    Vec4 *result;
    Vfpu_Vec3Add(&sum, first, second);
    result = &sum;
    out->x = sum.x;
    out->y = result->y;
    out->z = result->z;
}

void Vec3_Sub(const void *first, Vec3 *out, void *second)
{
    Vec4 diff;
    Vec4 *result;
    Vfpu_Vec3Sub(&diff, first, second);
    result = &diff;
    out->x = diff.x;
    out->y = result->y;
    out->z = result->z;
}

Vec3W *Vec3_AddTo(Vec3W *target, Vec3W *added)
{
    struct Vec3W result, sum;
    Vfpu_Vec3Add(&sum, target, added);
    result.x = sum.x;
    result.y = sum.y;
    result.z = sum.z;
    *target = result;
    return target;
}

void Vec3_Normalize(const void *vec, Vec3 *out)
{
    Vec4 unit;
    Vec4 *result;
    Vfpu_Vec3Normalize(&unit, vec);
    result = &unit;
    out->x = unit.x;
    out->y = result->y;
    out->z = result->z;
}
