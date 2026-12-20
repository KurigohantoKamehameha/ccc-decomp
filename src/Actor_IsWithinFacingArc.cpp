struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct P { float x, y, z; int w; };
struct A { char p[0x380]; P pos; };
extern "C" void Actor_GetPos(A *, P *);
extern "C" void Vfpu_Vec3Sub(Vec *, const P *, const P *);
extern "C" void Vfpu_Vec3Normalize(Vec *, const P *);
extern "C" float sceVfpuScalarAtan2(float, float);
extern "C" float Actor_GetYaw(A *);
extern "C" float func_08919A74(float, float);
extern "C" double fabs(double);
inline void Sub(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Normalize(P &o, const P &v) { Vec r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" int Actor_IsWithinFacingArc(A *a, float arc)
{
    P t;
    P p;
    Actor_GetPos(a, &p);
    P q = a->pos;
    Sub(t, q, p);
    p = t;
    Normalize(t, p);
    p = t;
    float dir = sceVfpuScalarAtan2(p.x, p.z);
    float d = func_08919A74(Actor_GetYaw(a), dir);
    float h = arc * 0.5f;
    if (fabs(d * 57.29578f) < h) return 1;
    return 0;
}
