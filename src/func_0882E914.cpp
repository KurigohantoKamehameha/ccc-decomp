struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
void Vfpu_Vec3Normalize(V *, const V *);
float Vfpu_Sqrtf(float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void Mul(V &o, const V &a, float k) { V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { V4 r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, V4 *); void func_08998BD4(V4 *, Mat *, V4 *); void *memcpy(void *, const void *, unsigned); double fabs(double); float sceVfpuScalarAtan2(float, float); }
inline float WL(float a) { if (a < -3.1415927f) a += 6.2831855f; return a; }
inline float Wrap(float a) { if (a > 3.1415927f) a -= 6.2831855f; else a = WL(a); return a; }
struct Cam { char p00[0x340]; V eye; char p350[0x58]; float lo, hi; };
extern "C" { float func_08919A0C(V *); float func_08919A54(V *); extern const double D_089B0358; }
inline void Apply(V &v, Mat &m) { V4 r, q; q.x = v.x; q.y = v.y; q.z = v.z; q.w = 1.0f; func_08998BD4(&r, &m, &q); if (r.w != 0.0f) { v.x = r.x / r.w; v.y = r.y / r.w; v.z = r.z / r.w; } else { v.x = r.x; v.y = r.y; v.z = r.z; } }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
extern "C" void func_0882E914(Cam *o, V *out)
{
    float lo = o->lo, hi = o->hi;
    if (lo == 0.0f && 360.0f == hi)
        return;
    V t, n;
    Mat m;
    V fwd, d;
    V *pt = &t;
    fwd.y = fwd.x = 0.0f;
    fwd.z = 1.0f;
    float s_lo2 = 0.017453292f * lo;
    float hi2 = hi * 0.017453292f;
    pt = &fwd;
    Sub(t, *out, o->eye);
    d = t;
    float len = Len(d);
    Nrm(t, d);
    d = t;
    float rx = func_08919A0C((&d));
    float a_ry = func_08919A54(&d);
    if (a_ry < 0.0f)
        a_ry = D_089B0358 - fabs(a_ry);
    if (a_ry >= hi2)
        a_ry = hi2;
    else
        if (s_lo2 > a_ry)
            a_ry = s_lo2;
    a_ry = Wrap(a_ry);
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, rx);
    sceVfpuMatrix4RotY(&m, &m, a_ry);
    Apply(fwd, m);
    Mul(n, *pt, len);
    Add(t, o->eye, n);
    *out = t;
}
