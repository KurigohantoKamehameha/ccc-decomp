struct __attribute__((aligned(16))) Vec { float x, y, z; int w; };
struct Actor { char p[0x1C]; int flags; char q[0xA50]; Vec vel; int fA80; char r[0x2C]; Vec goal; char s[0x10]; unsigned char moving; float time; };
extern "C" {
void Actor_GetPos(Actor *, Vec *);
void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
void Vfpu_Vec3Normalize(Vec *, const Vec *);
void Vfpu_Vec3Scale(Vec *, const Vec *, float);
float Vfpu_Sqrtf(float);
}
inline void Copy(Vec &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Norm(Vec &o, const Vec &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline Vec operator*(const Vec &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); return r; }
inline void Scale(Vec &o, const Vec &a, float k) { const Vec *p = &a; Vec r; Vfpu_Vec3Scale(&r, p, k); Copy(o, r); }
inline float Length(const Vec &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" void func_0880A128(Actor *a, Vec *target, float speed)
{
    Vec t, dir, delta, pos;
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
