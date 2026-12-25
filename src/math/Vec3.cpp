#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops_copy;

extern "C" {
extern float Angle_AbsDiffRad(float, float);
}

void Vec3_RotateX(Vec3 *o, Vec3 *v, float a)
{
    o->x = v->x;
    o->y = v->y * Vfpu_Cosf(a) - v->z * Vfpu_Sinf(a);
    o->z = v->y * Vfpu_Sinf(a) + v->z * Vfpu_Cosf(a);
}

void Vec3_RotateY(Vec3 *o, Vec3 *v, float a)
{
    o->x = v->x * Vfpu_Cosf(a) + v->z * Vfpu_Sinf(a);
    o->y = v->y;
    o->z = v->z * Vfpu_Cosf(a) - v->x * Vfpu_Sinf(a);
}

void Vec3_RotateAxis(Vec3W *out, Vec3W *v, Vec3W *axis, float angle)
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
    len = Vfpu_Sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    Normalize(n, *v);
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

float Vec3_GetPitch(Vec3 *v)
{
    return sceVfpuScalarAtan2(-v->y, Vfpu_Sqrtf(v->x * v->x + v->z * v->z));
}

float Vec3_GetYaw(Vec3 *v)
{
    return sceVfpuScalarAtan2(v->x, v->z);
}

float Vec3_PitchDiff(Vec3WA *a, Vec3WA *b)
{
    float x = Vec3_GetPitch((Vec3 *)a);
    return Angle_AbsDiffRad(x, Vec3_GetPitch((Vec3 *)b));
}

extern float Vec3_YawDiff(const void *a, const void *b)
{
    float x = Vec3_GetYaw((Vec3 *)a);
    return Angle_AbsDiffRad(x, Vec3_GetYaw((Vec3 *)b));
}

void Vec3_NormalizeXZ(const void *arg0, void *arg1)
{
    float new_var2;
    float temp_f12;
    float new_var;
    float temp_f13;
    float var_f13;
    temp_f12 = *((float *)(((signed char *)arg0) + 0));
    temp_f13 = *((float *)(((signed char *)arg0) + 8));
    var_f13 = Vfpu_Sqrtf((temp_f12 * temp_f12) + (temp_f13 * temp_f13));
    if (var_f13 != 0.0f) {
        var_f13 = 1.0f / var_f13;
    }
    new_var2 = (float)((*((float *)(((signed char *)arg0) + 0))) * var_f13);
    new_var = (float)((*((float *)(((signed char *)arg0) + 8))) * var_f13);
    *((float *)(((signed char *)arg1) + 4)) = 0.0f;
    *((float *)(((signed char *)arg1) + 0)) = new_var2;
    *((float *)(((signed char *)arg1) + 8)) = new_var;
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

Vec3 *Vec3_Transform(Vec3 *o, Mat4 *m, Vec3 *v)
{
    struct Vec4 r, t;
    t.x = v->x;
    t.y = v->y;
    t.z = v->z;
    t.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, m, &t);
    if (r.w != 0.0f) {
        o->x = r.x / r.w;
        o->y = r.y / r.w;
        o->z = r.z / r.w;
    } else {
        o->x = r.x;
        o->y = r.y;
        o->z = r.z;
    }
    return o;
}

float Vec3_LengthSq(Vec3 *p0)
{
    return (((p0->x * p0->x) + (p0->y * p0->y)) + (p0->z * p0->z));
}

float Vec3_Distance(Vec3 *a, Vec3 *b)
{
    return Vfpu_Sqrtf(Vec3_DistanceSq(a, b));
}

float Vec3_DistanceSq(Vec3 *a, Vec3 *b)
{
    struct Vec3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    return Vec3_LengthSq(&d);
}

Vec3 *Vec3_Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

void *Vec3_Copy(void *arg0, void *arg1)
{
    (*(float *)((char *)arg0 + 0)) = (float)(*(float *)((char *)arg1 + 0));
    (*(float *)((char *)arg0 + 4)) = (float)(*(float *)((char *)arg1 + 4));
    (*(float *)((char *)arg0 + 8)) = (float)(*(float *)((char *)arg1 + 8));
    return arg0;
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

extern void Vec3_Scale(int a, Vec3 *o, float arg2)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Scale(&t, (const void *)a, arg2);
    new_var2 = &t;
    new_var = o;
    new_var->x = t.x;
    o->y = (*new_var2).y;
    o->z = (*new_var2).z;
}

extern void Vec3_Add(int a, Vec3 *o, void *arg2)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Add(&t, (const void *)a, arg2);
    new_var2 = &t;
    new_var = o;
    new_var->x = t.x;
    o->y = (*new_var2).y;
    o->z = (*new_var2).z;
}

extern void Vec3_Sub(int a, Vec3 *o, void *arg2)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Sub(&t, (const void *)a, arg2);
    new_var2 = &t;
    new_var = o;
    new_var->x = t.x;
    o->y = (*new_var2).y;
    o->z = (*new_var2).z;
}

Vec3W *Vec3_AddTo(Vec3W *a, Vec3W *b)
{
    struct Vec3W r, t;
    Vfpu_Vec3Add(&t, a, b);
    r.x = t.x;
    r.y = t.y;
    r.z = t.z;
    *a = r;
    return a;
}

extern void Vec3_Normalize(int a, Vec3 *o)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Normalize(&t, (const void *)a);
    new_var2 = &t;
    new_var = o;
    new_var->x = t.x;
    o->y = (*new_var2).y;
    o->z = (*new_var2).z;
}
