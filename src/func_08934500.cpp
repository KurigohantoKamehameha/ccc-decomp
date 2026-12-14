struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct P { float x, y, z; int w; };
struct A { char p[0x380]; P pos; };
extern "C" void Vfpu_Vec3Sub(Vec *, const void *, const void *);
extern "C" void Actor_GetPos(A *, Vec *);
extern "C" void *func_089617B4(void);
extern "C" int func_08918F5C(void *, const Vec *, const P *);
extern "C" float func_08999498(float);
inline void Sub(P &o, const void *a, const void *b) { Vec r; Vfpu_Vec3Sub(&r, a, b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" float func_08934500(A *a, float r)
{
    P h;
    Vec p;
    P q;
    P d;
    int k;
    float l;
    Actor_GetPos(a, &p);
    q = a->pos;
    k = func_08918F5C(func_089617B4(), &p, &q);
    if (k == -1 || k < 4) {
        Sub(d, &p, &q);
        h = d;
        h.y = 0.0f;
        return func_08999498(h.x * h.x + h.y * h.y + h.z * h.z) - r;
    }
    return k * 4 - r;
}
