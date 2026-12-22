struct __attribute__((aligned(16))) Vec { float x, y, z; int w; };
extern "C" {
void Vfpu_Vec3Scale(Vec *, const Vec *, float);
void Vfpu_Vec3Add(Vec *, const Vec *, const Vec *);
void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
void func_089197A4(Vec *, const Vec *, float);
void func_0891A0D0(const Vec *, Vec *);
void func_08919840(Vec *, const Vec *, float);
void func_0882C544(void *, float);
}
inline void Copy(Vec &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Scale(Vec &o, const Vec &a, float k) { const Vec *q = &a; Vec r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Add(Vec &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Sub(Vec &o, const Vec &a, const Vec &b) { const Vec *q = &a; Vec r; Vfpu_Vec3Sub(&r, q, &b); Copy(o, r); }
inline void AddTo(Vec &h, const Vec &b) { Vec t; Add(t, h, b); h = t; }
extern "C" void func_0882D65C(void *cam, Vec *out, const Vec *at, const Vec *dir, float dist, float pitch, float yaw, float roll)
{
    Vec a, d, e, f;
    Vec up, g, h;
    up.x = 0;
    up.y = 0;
    up.z = 1.0f;
    Scale(a, up, dist);
    Add(g, *at, a);
    const Vec &gr = g;
    Vec *w = &h;
    Sub(d, gr, *at);
    func_089197A4(w, &d, pitch * 0.0174532924f);
    AddTo(h, *at);
    w = &f;
    func_0891A0D0(dir, &a);
    func_08919840(w, &a, yaw * 0.0174532924f);
    Scale(d, *w, dist);
    Add(e, *at, d);
    *out = e;
    out->y = h.y;
    func_0882C544(cam, roll * 0.0174532924f);
}
