struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct __attribute__((aligned(16))) P { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) M4 { float m[4][4]; };
struct Track { int end; int n; void *keys; };
struct Anim { Track pos[3]; Track look[3]; Track rot[3]; Track fov; Track roll; int len; int flags; };
struct Cam { int flags; int p4[4]; float fov; int p18[2]; P pos; P look; int p40[4]; float roll; };
extern "C" {
void func_088F1D30(P *, Track *, float);
void func_088F1EA0(P *, Track *, float);
float func_088F1FF8(Track *, float);
void func_089198DC(P *, P *, P *, float);
void Vfpu_Vec3Add(Vec *, const P *, const P *);
void Vfpu_Vec3Sub(Vec *, const P *, const P *);
void Vfpu_Vec3Scale(Vec *, const P *, float);
void Vfpu_Vec3Normalize(Vec *, const P *);
float Vfpu_Sqrtf(float);
void Vfpu_Mat4Identity(M4 *);
void sceVfpuMatrix4RotX(M4 *, M4 *, float);
void sceVfpuMatrix4RotY(M4 *, M4 *, float);
void sceVfpuMatrix4RotZ(M4 *, M4 *, float);
void func_08998BD4(V4 *, M4 *, V4 *);
float atanf(float);
float tanf(float);
void func_088F2104(Anim *a, Cam *c, float *time, P *origin, bool loop, float angle);
}
inline void Copy(P &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Sub(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul(P &o, const P &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(P &o, const P &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline float Len(const P &a) { return Vfpu_Sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
inline float Fov(float f, float k) { f = atanf(35.991871f / (f * 2.0f)) * 2.0f; return atanf(tanf(f * 0.5f) / k) * 2.0f; }
void func_088F2104(Anim *a, Cam *c, float *time, P *origin, bool loop, float angle)
{
    P p, s, d, n, base, up, dir, rel;
    P *pup = &up;
    float len = (float)a->len;
    if (loop) {
        if (len < *time) *time = 0.0f;
    } else {
        if (len < *time) *time = len;
    }
    func_088F1D30(&p, a->pos, *time);
    base = p;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    func_088F1D30(&d, a->look, *time);
    Add(s, d, *origin);
    Add(p, s, base);
    c->pos = p;
    Sub(d, c->pos, *origin);
    rel = d;
    func_089198DC(&d, &rel, &up, angle);
    dir = d;
    Nrm(n, dir);
    P *pn = &n; Mul(s, *pn, Len(rel));
    Add(d, *origin, s);
    c->pos = d;
    if (a->flags & 2) {
        P q, u, ang;
        M4 m;
        V4 r, f;
        P v;
        func_088F1EA0(&ang, a->rot, *time);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotX(&m, &m, ang.x * 0.017453292f);
        sceVfpuMatrix4RotY(&m, &m, ang.y * 0.017453292f);
        sceVfpuMatrix4RotZ(&m, &m, ang.z * 0.017453292f);
        float l = -Len(rel); f.x = 0.0f; f.y = 0.0f; f.z = l;
        f.w = 0.0f;
        V4 *pf = &f; func_08998BD4(&r, &m, pf);
        float x = r.x, y = r.y, z = r.z; v.x = x; v.y = y; v.z = z;
        P *pv = &v; func_089198DC(&q, pv, &up, angle);
        dir = q;
        Nrm(u, dir);
        P *pu = &u; Add(q, c->pos, *pu);
        c->look = q;
    } else {
        P q, u, v, w;
        P *pq = &q;
        func_088F1D30(&v, a->rot, *time);
        Add(u, v, *origin);
        Add(q, u, base);
        c->look = q;
        Sub(v, c->look, *origin);
        rel = v;
        func_089198DC(&v, &rel, &up, angle);
        dir = v;
        Nrm(w, dir);
        P *pw = &w; Mul(u, *pw, Len(rel));
        Add(v, *origin, u);
        c->look = v;
    }
    {
        float k = 1.7647059f;
        float f = func_088F1FF8(&a->fov, *time);
        f = atanf(35.991871f / (f * 2.0f)) * 2.0f;
        c->fov = atanf(tanf(f * 0.5f) / k) * 2.0f;
    }
    if (a->flags & 2) {
        P ang;
        func_088F1EA0(&ang, a->rot, *time);
        c->roll = -ang.z;
    } else {
        c->roll = -func_088F1FF8(&a->roll, *time);
    }
    c->flags |= 2;
    c->flags |= 1;
}
