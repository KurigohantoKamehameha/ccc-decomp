#include "game/vec.h"

struct Actor { char p[0x1C]; int flags; char q[0xA50]; Vec3WA vel; int fA80; char r[0x2C]; Vec3WA goal; char s[0x10]; unsigned char moving; float time; };
extern "C" {
void Actor_GetPos(Actor *, Vec3WA *);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
float Vfpu_Sqrtf(float);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Norm(Vec3WA &o, const Vec3WA &a) { Vec3WA r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline Vec3WA operator*(const Vec3WA &a, float k) { Vec3WA r; Vfpu_Vec3Scale(&r, &a, k); return r; }
inline void Scale(Vec3WA &o, const Vec3WA &a, float k) { const Vec3WA *p = &a; Vec3WA r; Vfpu_Vec3Scale(&r, p, k); Copy(o, r); }
inline float Length(const Vec3WA &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" void func_0880A128(Actor *a, Vec3WA *target, float speed)
{
    Vec3WA t, dir, delta, pos;
    Actor_GetPos(a, &pos);
    Sub(t, *target, pos);
    delta = t;
    Norm(dir, delta);
    Scale(t, dir, speed);
    a->vel = t;
    a->time = Length(delta) / speed;
    a->goal = *target;
    a->moving = 1;
    a->fA80 |= 1;
    a->flags |= 0x10;
}
