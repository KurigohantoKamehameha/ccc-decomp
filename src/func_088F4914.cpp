struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct __attribute__((aligned(16))) P { float x, y, z; int w; };
struct __attribute__((aligned(16))) Q { float x, y, z, w; };
extern "C" { double fabs(double); void Vfpu_Vec3Sub(Vec *, const P *, const P *); void Vfpu_Vec3Add(Vec *, const P *, const P *); void Vfpu_Vec3Scale(Vec *, const P *, float); void Vfpu_Vec3Normalize(Vec *, const P *); void func_08998A2C(Q *, const Q *, float); float func_08998954(const P *, const P *); void func_08998984(P *, const P *, const P *); int func_088F4668(Q *, const P *, const P *, const P *, float, float); }
inline void Copy(P &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul(P &o, const P &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(P &o, const P &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline Q Neg(const Q &a) { Q r; func_08998A2C(&r, &a, -1.0f); return r; }
inline void NegS(Q *o) { *o = Neg(*o); }
inline void Add4(P &o, const P &a, const P &b) { const P *q = &b; Vec r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline float Dot(const P &a, const P &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
extern "C" int func_088F4914(Q *out, const P *c, const P *tri, P *n, int num, int flag, float rad)
{
    P dir, hit, pt, t, cr, e, f, nn;
    P *pp = &pt;
    float d = -Dot(*n, tri[0]);
    d = Dot(*n, *c) + d;
    if (fabs((double)d) < rad) {
        Mul(t, *n, -d);
        Add4(pt, *c, t);
        hit = pt;
        int i;
        for (i = 0; i < num; i++) {
            int j = 0;
            if (i != num - 1) j = i + 1;
            Sub(e, tri[i], tri[j]);
            P *pe = &e;
            Sub(f, tri[i], hit);
            P *pf = &f;
            func_08998984(&cr, pe, &f);
            dir = cr;
            if (func_08998954(n, &dir) < 0.0f) break;
        }
        if (i == num) {
            out->x = hit.x;
            out->y = hit.y;
            out->z = hit.z;
            if (d < 0.0f) {
                out->w = d + rad;
                NegS(out);
            } else out->w = rad - d;
            return 1;
        }
        if (flag != 1) {
            for (i = 0; i < num; i++) {
                int j = 0;
                if (i != num - 1) j = i + 1;
                if (func_088F4668(out, &tri[i], &tri[j], c, 0.0f, rad)) {
                    n->x = c->x - out->x;
                    n->y = c->y - out->y;
                    n->z = c->z - out->z;
                    P *pn = &nn;
        Nrm(nn, *n);
        *n = nn;
                    return 2;
                }
            }
        }
    }
    return 0;
}
