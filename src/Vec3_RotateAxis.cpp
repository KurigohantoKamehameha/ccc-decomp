#include "game/vec_copy.h"
#include "game/vec.h"

extern "C" void Vfpu_QuatFromAxisAngle(Vec4 *, Vec4 *, float);
extern "C" void Vfpu_QuatConjugate(Vec4 *, Vec4 *);
extern "C" void Vfpu_QuatMul(Vec4 *, Vec4 *, Vec4 *);
extern "C" void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3W *);
extern "C" float Vfpu_Sqrtf(float);

inline void Normalize(Vec3W &o, const Vec3W &v)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &v);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

extern "C" void Vec3_RotateAxis(Vec3W *out, Vec3W *v, Vec3W *axis, float angle)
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
