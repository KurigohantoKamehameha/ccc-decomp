struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct P { float x, y, z; int w; };
extern "C" void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
extern "C" float func_08999498(float);
inline void Sub(P &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" int func_088F4128(const Vec *a, const Vec *b, float *out, float r0, float r1)
{
    P d, q;
    Sub(d, *a, *b);
    q = d;
    float l = func_08999498(q.x * q.x + q.y * q.y + q.z * q.z);
    if (r0 + r1 < l) return 0;
    *out = r0 + r1 - l;
    return 1;
}
