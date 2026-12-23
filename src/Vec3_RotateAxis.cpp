#include "game/vec.h"

struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
extern "C" void func_08999998(Vec4 *, Vec4 *, float);
extern "C" void func_08999980(Vec4 *, Vec4 *);
extern "C" void func_089998B8(Vec4 *, Vec4 *, Vec4 *);
extern "C" void Vfpu_Vec3Normalize(Vec *, const Vec3W *);
extern "C" float Vfpu_Sqrtf(float);
inline void Normalize(Vec3W &o, const Vec3W &v) { Vec r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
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
    func_08999998(&rot, &a, angle);
    func_08999980(&inv, &rot);
    len = Vfpu_Sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    Normalize(n, *v);
    t.x = n.x;
    t.y = n.y;
    t.z = n.z;
    t.w = 0.0f;
    func_089998B8(&t, &inv, &t);
    func_089998B8(&t, &t, &rot);
    out->x = t.x * len;
    out->y = t.y * len;
    out->z = t.z * len;
}
