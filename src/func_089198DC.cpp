struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct P { float x, y, z; int w; };
struct Q { float x, y, z, w; };
extern "C" void func_08999998(Q *, Q *, float);
extern "C" void func_08999980(Q *, Q *);
extern "C" void func_089998B8(Q *, Q *, Q *);
extern "C" void Vfpu_Vec3Normalize(Vec *, const P *);
extern "C" float func_08999498(float);
inline void Normalize(P &o, const P &v) { Vec r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" void func_089198DC(P *out, P *v, P *axis, float angle)
{
    Q a;
    Q rot;
    Q inv;
    Q t;
    P n;
    float len;
    a.w = 0.0f;
    a.x = axis->x;
    a.y = axis->y;
    a.z = axis->z;
    func_08999998(&rot, &a, angle);
    func_08999980(&inv, &rot);
    len = func_08999498(v->x * v->x + v->y * v->y + v->z * v->z);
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
