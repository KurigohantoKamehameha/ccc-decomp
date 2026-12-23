struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct __attribute__((aligned(16))) P { float x, y, z; int w; };
extern "C" {
double fabs(double);
void Vfpu_Vec3Sub(Vec *, const P *, const P *);
void Vfpu_Vec3Add(Vec *, const P *, const P *);
void Vfpu_Vec3Scale(Vec *, const P *, float);
void Vfpu_Vec3Normalize(Vec *, const P *);
float func_08998954(const P *, const P *);
void func_08998984(P *, const P *, const P *);
int func_088F4668(Vec *, const P *, const P *, const P *, float, float);
}
inline void Copy(P &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(P &o, const P &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(P &o, const P &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
extern "C" int func_088F4E08(Vec *out, const P *a, const P *tri, P *n, float radius, int num)
{
    P dir, hit, pt, st, c, e, f, q;
    float d = -(n->x * tri->x + n->y * tri->y + n->z * tri->z);
    d = n->x * a->x + n->y * a->y + n->z * a->z + d;
    if (!(fabs(d) < radius)) return 0;
    int i;
    Mul(st, *n, -d);
    P *ps = &st;
    Add(pt, *a, st);
    hit = pt;
    for (i = 0; i < num; i++) {
        int j = 0;
        if (i != num - 1) j = i + 1;
        Sub(e, tri[i], tri[j]);
        P *pe = &e;
        Sub(f, tri[i], hit);
        P *pf = &f; func_08998984(&c, pe, &f);
        dir = c;
        if (func_08998954(n, &dir) < 0.0f) break;
    }
    if (i == num) {
        out->x = hit.x;
        out->y = hit.y;
        out->z = hit.z;
        out->w = radius - d;
        return 1;
    }
    for (i = 0; i < num; i++) {
        int j = 0;
        if (i != num - 1) j = i + 1;
        if (func_088F4668(out, &tri[i], &tri[j], a, 0.0f, radius)) {
            n->x = a->x - out->x;
            n->y = a->y - out->y;
            n->z = a->z - out->z;
            P *pq = &q; Nrm(q, *n);
            *n = q;
            return 2;
        }
    }
    return 0;
}
