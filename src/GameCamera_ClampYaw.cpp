#include "game/vec.h"
#include "game/game_camera.h"
extern "C" {
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
float Vfpu_Sqrtf(float);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { const Vec3WA *q = &b; Vec3WA r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline Vec3WA operator-(const Vec3WA &a, const Vec3WA &b) { Vec3WA o; Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Vec3WA operator+(const Vec3WA &a, const Vec3WA &b) { Vec3WA o; Vec3WA r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Vec3WA operator*(const Vec3WA &a, float k) { Vec3WA o; Vec3WA r; const Vec3WA *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec3WA r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void operator+=(Vec3WA &a, const Vec3WA &b) { Vec3WA n; Vec3WA *p = &n; Add(n, a, b); a = n; }
inline float Len(const Vec3WA &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
struct Mat { Vec4A r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec4A *); void func_08998BD4(Vec4A *, Mat *, Vec4A *); void *memcpy(void *, const void *, unsigned); double fabs(double); float sceVfpuScalarAtan2(float, float); }
inline float WL(float a) { if (a < -3.1415927f) a += 6.2831855f; return a; }
inline float Wrap(float a) { if (a > 3.1415927f) a -= 6.2831855f; else a = WL(a); return a; }

extern "C" { float Vec3_GetPitch(Vec3WA *); float Vec3_GetYaw(Vec3WA *); extern const double D_089B0358; }
inline void Apply(Vec3WA &v, Mat &m) { Vec4A r, q; q.x = v.x; q.y = v.y; q.z = v.z; q.w = 1.0f; func_08998BD4(&r, &m, &q); if (r.w != 0.0f) { v.x = r.x / r.w; v.y = r.y / r.w; v.z = r.z / r.w; } else { v.x = r.x; v.y = r.y; v.z = r.z; } }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { Vec3WA r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
extern "C" void GameCamera_ClampYaw(GameCamera *camera, Vec3WA *out)
{
    float lo = camera->yawMin, hi = camera->yawMax;
    if (lo == 0.0f && 360.0f == hi)
        return;
    Vec3WA t, n;
    Mat m;
    Vec3WA fwd, d;
    Vec3WA *pt = &t;
    fwd.y = fwd.x = 0.0f;
    fwd.z = 1.0f;
    float s_lo2 = 0.017453292f * lo;
    float hi2 = hi * 0.017453292f;
    pt = &fwd;
    Sub(t, *out, camera->eye);
    d = t;
    float len = Len(d);
    Nrm(t, d);
    d = t;
    float rx = Vec3_GetPitch((&d));
    float a_ry = Vec3_GetYaw(&d);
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
    Add(t, camera->eye, n);
    *out = t;
}
