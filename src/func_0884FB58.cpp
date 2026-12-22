struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
void func_08919840(V *, float, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { const V *q = &a; V r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void AddEq(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
inline void Rot(V &q, const V &a, float k, V &n) { V *w = &q; Nrm(n, a); func_08919840(w, k, &n); }
struct Unit { char pad0[0x18]; int f18; };
struct Battle { char pad0[0xF4]; Unit* units[4]; };
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
extern "C" void func_0884FB58(Battle *b, V *dir, V *pos, bool side, int flag)
{
    float w = 0.4f, f;
    if (!flag) f = -1.0f; else f = -4.7f;
    if (side && At(b->units, 1)) { if (At(b->units, 1)->f18 == 0x28) { w = 1.0f; f = -1.0f; } }
    else if (!side && At(b->units, 0)) { if (At(b->units, 0)->f18 == 0x12 || At(b->units, 0)->f18 == 0x14) { if (!flag) f = -1.3f; } }
    if (!flag) {
        V s, n;
        if (side) { V s, q, n; Rot(q, *dir, 1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        else { V s, q, n; Rot(q, *dir, -1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        Nrm(n, *dir); Mul(s, n, f); AddEq(*pos, s);
    } else {
        V s, n;
        if (side) { V s, q, n; Rot(q, *dir, 1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        else { V s, q, n; Rot(q, *dir, -1.57079637f, n); Mul(s, q, w); AddEq(*pos, s); }
        Nrm(n, *dir); Mul(s, n, f); AddEq(*pos, s);
    }
}
