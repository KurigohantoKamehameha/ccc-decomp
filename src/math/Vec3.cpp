#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/angle_funcs.h"

using namespace vec_ops_copy;

void Vec3_RotateX(Vec3 *out, Vec3 *vector, float a)
{
    out->x = vector->x;
    out->y = vector->y * Vfpu_Cosf(a) - vector->z * Vfpu_Sinf(a);
    out->z = vector->y * Vfpu_Sinf(a) + vector->z * Vfpu_Cosf(a);
}

void Vec3_RotateY(Vec3 *out, Vec3 *vector, float a)
{
    out->x = vector->x * Vfpu_Cosf(a) + vector->z * Vfpu_Sinf(a);
    out->y = vector->y;
    out->z = vector->z * Vfpu_Cosf(a) - vector->x * Vfpu_Sinf(a);
}

void Vec3_RotateAxis(Vec3W *out, Vec3W *vector, Vec3W *axis, float angle)
{
    Vec4 a;
    Vec4 rot;
    Vec4 inv;
    Vec4 t;
    Vec3W n;
    float len;
    a.w = 0.0f;
    a.x = axis->x;
    a.y = axis->y;
    a.z = axis->z;
    Vfpu_QuatFromAxisAngle(&rot, &a, angle);
    Vfpu_QuatConjugate(&inv, &rot);
    len = Vfpu_Sqrtf(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    Normalize(n, *vector);
    t.x = n.x;
    t.y = n.y;
    t.z = n.z;
    t.w = 0.0f;
    Vfpu_QuatMul(&t, &inv, &t);
    Vfpu_QuatMul(&t, &t, &rot);
    out->x = t.x * len;
    out->y = t.y * len;
    out->z = t.z * len;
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
    float x = Vec3_GetPitch((Vec3 *)from);
    return Angle_AbsDiffRad(x, Vec3_GetPitch((Vec3 *)to));
}

float Vec3_YawDiff(const void *a, const void *b)
{
    float x = Vec3_GetYaw((Vec3 *)a);
    return Angle_AbsDiffRad(x, Vec3_GetYaw((Vec3 *)b));
}

void Vec3_NormalizeXZ(const void *in, void *out)
{
    const Vec3 *vector = (const Vec3 *)in;
    float scale = Vfpu_Sqrtf(vector->x * vector->x + vector->z * vector->z);
    if (scale != 0.0f)
        scale = 1.0f / scale;
    float x = vector->x * scale;
    float z = vector->z * scale;
    ((Vec3 *)out)->y = 0.0f;
    ((Vec3 *)out)->x = x;
    ((Vec3 *)out)->z = z;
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
    float s = Vfpu_Sqrtf(in->x * in->x + in->z * in->z);
    if (s != 0.0f)
        s = 1.0f / s;
    *out = V(in->x * s, 0.0f, in->z * s, 0.0f);
}

Vec3 *Vec3_Transform(Vec3 *out, Mat4 *matrix, Vec3 *vector)
{
    struct Vec4 r, t;
    t.x = vector->x;
    t.y = vector->y;
    t.z = vector->z;
    t.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, matrix, &t);
    if (r.w != 0.0f) {
        out->x = r.x / r.w;
        out->y = r.y / r.w;
        out->z = r.z / r.w;
    } else {
        out->x = r.x;
        out->y = r.y;
        out->z = r.z;
    }
    return out;
}

float Vec3_LengthSq(Vec3 *p0)
{
    return (((p0->x * p0->x) + (p0->y * p0->y)) + (p0->z * p0->z));
}

float Vec3_Distance(Vec3 *from, Vec3 *to)
{
    return Vfpu_Sqrtf(Vec3_DistanceSq(from, to));
}

float Vec3_DistanceSq(Vec3 *from, Vec3 *to)
{
    struct Vec3 d;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    return Vec3_LengthSq(&d);
}

Vec3 *Vec3_Set(Vec3 *vector, float x, float y, float z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    return vector;
}

void *Vec3_Copy(void *out, void *in)
{
    Vec3 *to = (Vec3 *)out;
    Vec3 *from = (Vec3 *)in;
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    return to;
}

struct T {
    float a, b, c;
    int d;
};

void *Vec3_CopyIfSet(void *d, const void *s)
{
    if ((const T *)s)
        *((T *)d) = *((const T *)s);
    return ((T *)d);
}

void Vec3_Scale(int a, Vec3 *out, float arg2)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Scale(&t, (const void *)a, arg2);
    new_var2 = &t;
    new_var = out;
    new_var->x = t.x;
    out->y = (*new_var2).y;
    out->z = (*new_var2).z;
}

void Vec3_Add(int a, Vec3 *out, void *arg2)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Add(&t, (const void *)a, arg2);
    new_var2 = &t;
    new_var = out;
    new_var->x = t.x;
    out->y = (*new_var2).y;
    out->z = (*new_var2).z;
}

void Vec3_Sub(int a, Vec3 *out, void *arg2)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Sub(&t, (const void *)a, arg2);
    new_var2 = &t;
    new_var = out;
    new_var->x = t.x;
    out->y = (*new_var2).y;
    out->z = (*new_var2).z;
}

Vec3W *Vec3_AddTo(Vec3W *from, Vec3W *to)
{
    struct Vec3W r, t;
    Vfpu_Vec3Add(&t, from, to);
    r.x = t.x;
    r.y = t.y;
    r.z = t.z;
    *from = r;
    return from;
}

void Vec3_Normalize(int a, Vec3 *out)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Normalize(&t, (const void *)a);
    new_var2 = &t;
    new_var = out;
    new_var->x = t.x;
    out->y = (*new_var2).y;
    out->z = (*new_var2).z;
}
