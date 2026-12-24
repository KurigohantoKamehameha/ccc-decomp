#include "game/battle.h"
#include "game/battle_camera.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *); float Vfpu_Sqrtf(float); void Vec3_RotateAxis(V *, const V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void Add3(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline V Nrm(const V &a) { V o; V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); return o; }
inline float Len2(const V &d) { float x = d.x, y = d.y, z = d.z; return Vfpu_Sqrtf(x * x + y * y + z * z); }
inline float Len3(const V &d) { float r = d.x * d.x + d.y * d.y; r += d.z * d.z; return Vfpu_Sqrtf(r); }
inline float Dot(const V &a, const V &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Len4(const V &d) { return Vfpu_Sqrtf(Dot(d, d)); }
inline V NrmQ(const V &a) { V o; V r; const V *q = &a; Vfpu_Vec3Normalize(&r, q); Copy(o, r); return o; }
inline V NrmR(const V &a) { V o; V r; V *q = &r; Vfpu_Vec3Normalize(q, &a); Copy(o, r); return o; }
inline void AddQ(V &o, const V &a, const V &b) { V r; const V *q = &b; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void AddR(V &o, const V &a, const V &b) { V r; V *q = &r; Vfpu_Vec3Add(q, &a, &b); Copy(o, r); }
inline V PlusQ(const V &a, const V &b) { V o; V r; const V *q = &b; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); return o; }
inline V PlusR(const V &a, const V &b) { V o; V r; V *q = &r; Vfpu_Vec3Add(q, &a, &b); Copy(o, r); return o; }
inline V PlusS(const V &a, const V &b) { V o; V r; const V *p = &a; Vfpu_Vec3Add(&r, p, &b); Copy(o, r); return o; }
inline float LenZ(const V &d) { float z = d.z; return Vfpu_Sqrtf(d.x * d.x + d.y * d.y + z * z); }
inline float LenP(const V &d) { const V *p = &d; return Vfpu_Sqrtf(p->x * p->x + p->y * p->y + p->z * p->z); }
inline float LenQ(const V &d) { float x = d.x * d.x, y = d.y * d.y, z = d.z * d.z; return Vfpu_Sqrtf(x + y + z); }
inline V Dir(const V &a, const V &b) { V d = a - b; return Nrm(d); }
inline float Len(const V &d) { return Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z); }

struct Cam { char p00[0x70]; V f70, f80; char p90[0x2A0]; V f330, f340; char p350[0xA4]; int f3F4; char p3F8[0x18]; int f410; char p414[0xC]; V f420, f430; char p440[8]; int f448[8]; float f468[8]; void PutAt(V *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } };
extern "C" { int GameCamera_PlaceForShot(Cam *, V *, V *, BattleCameraShot *); }
inline void EaseA(float &r, const int &mode, int d, int tot, const float &a, const float &b)
{
    if (d >= tot) r = a + b;
    else switch (mode) {
    case 0: if (d > 0) { r = a + (a + b - a) * (float)d / (float)tot; break; } r = a; break;
    case 1: if (d > 0) { r = a + (a + b - a) * (float)((tot * 2 - d + 1) * d / 2) / (float)((tot + 1) * tot / 2); break; } r = a; break;
    case 2: if (d > 0) { r = a + (a + b - a) * (float)((d - 1) * d / 2) / (float)((tot - 1) * tot / 2); break; } r = a; break;
    }
}
inline void EaseB(float &r, const int &mode, int d, int tot, float a, const float &b)
{
    if (d >= tot) r = b;
    else switch (mode) {
    case 0: r = a + (b - a) * (float)d / (float)tot; break;
    case 1: r = a + (b - a) * (float)((tot * 2 - d + 1) * d / 2) / (float)((tot + 1) * tot / 2); break;
    case 2: r = a + (b - a) * (float)((d - 1) * d / 2) / (float)((tot - 1) * tot / 2); break;
    }
}
inline void Mix(Cam *s, V &p, V &q, V &n, float k, int m) { if (m) { p = s->f70 + (p - s->f70) * k; q = s->f80 + (q - s->f80) * k; } else { Add3(n, s->f70, (p - s->f70) * k); p = n; Add3(n, s->f80, (q - s->f80) * k); q = n; } }
inline void AddS(V &o, const V &a, const V &b) { V r; const V *p = &a; Vfpu_Vec3Add(&r, p, &b); Copy(o, r); }
inline void AddT(V &o, const V &a, const V &b) { V r; const V *p = &a, *q = &b; Vfpu_Vec3Add(&r, p, q); Copy(o, r); }
inline void AddU(V &o, const V &a, const V &b) { V r; const V *q = &b, *p = &a; V *z = &r; Vfpu_Vec3Add(z, p, q); Copy(o, r); }
inline float LenA(const V &d) { float x = d.x, y = d.y; x *= x; y *= y; float z = d.z; z *= z; return Vfpu_Sqrtf(x + y + z); }
inline float Sq(float v) { return v * v; }
inline float LenB(const V &d) { return Vfpu_Sqrtf(Sq(d.x) + Sq(d.y) + Sq(d.z)); }
inline float LenC(V d) { return Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z); }
inline float LenD(const V &a, const V &b) { return Len(a - b); }
inline void Sub3(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul3(V &o, const V &a, float k) { V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline float Rad(float w) { return w * 0.017453292f; }
inline void Rot2(V *r, const V *a, const V *u, float w) { Vec3_RotateAxis(r, a, u, w * 0.017453292f); }
inline void Rot3(V &r, const V &a, const V &u, float w) { V *pr = &r; const V *pa = &a, *pu = &u; w = w * 0.017453292f; Vec3_RotateAxis(pr, pa, pu, w); }
inline void Rot4(V &r, const V &a, const V &u, const float &w) { Vec3_RotateAxis(&r, &a, &u, w * 0.017453292f); }
inline V Rot5(const V &a, const V &u, float w) { V r; Vec3_RotateAxis(&r, &a, &u, w * 0.017453292f); return r; }
inline void Rot6(V *r, const V &a, const V &u, float w) { Vec3_RotateAxis(r, &a, &u, w * 0.017453292f); }
inline void Rot(V &r, const V &a, const V &u, float w) { Vec3_RotateAxis(&r, &a, &u, w * 0.017453292f); }
extern "C" void GameCamera_UpdateShot(Cam *cam)
{
    Battle *b = Battle_Get();
    if (!b) return;
    V t; V *pt = &t;
    BattleCameraData *c = b->camera; int id = cam->f3F4; BattleCameraShot e = c->shots[id];
    V p, q, n;
    V *pn = &n;
    Copy(t, cam->f340); p = t; cam->PutAt(&t); q = t;
    int wp = 1, wq = 1;
    if (e.kind == 0 && cam->f410 > 0) { wq = 0; wp = 0; }
    else {
        float k = 0.25f;
        for (unsigned int i = 0; i < 8; i++) if (id == cam->f448[i]) { k = cam->f468[i]; break; }
        int go = 1;
        if (e.kind == 2 && cam->f410 > 0) wp = 0;
        else if (e.kind == 3 && cam->f410 > 0) { go = 0; wp = 0; wq = 0; }
        else if (e.kind == 4 && e.frames < cam->f410) { go = 0; wp = 0; wq = 0; }
        if (go && GameCamera_PlaceForShot(cam, &p, &q, &e)) {
            cam->f420 = p; cam->f430 = q;
            if (e.kind != 0 && e.kind != 2 && e.kind != 4) {
                if (go) { Add3(n, cam->f70, (p - cam->f70) * k); p = n; Add3(n, cam->f80, (q - cam->f80) * k); q = n; } else { p = cam->f70 + (p - cam->f70) * k; q = cam->f80 + (q - cam->f80) * k; }
            }
        }
    }
    if (e.dollyStart > 0) {
        int d = cam->f410 - e.dollyStart;
        if (d >= 0) { float v = 0.0f; EaseA(v, e.mode, d, e.dollyFrames, e.dist, e.endDist); { const V &d = p - q; p = PlusQ(q, Nrm(d) * v); } { V x; V *px = &x; } wp = 1; }
    }
    if (e.orbitStart > 0) {
        int d = cam->f410 - e.orbitStart;
        if (d >= 0) {
            float a = 0.0f; float w = a; EaseB(w, e.mode, d, e.orbitFrames, a, e.orbitAngle);
            { V df, m, up; V *pf = &df; V *pm = &m; const V *pu = &up; up.x = a; up.y = 1.0f; up.z = a; V dir = NrmQ(p - q); V r; const V *pd = &dir; Sub3(df, p, q); float len = LenB(df); Vec3_RotateAxis(&r, pd, pu, w * 0.017453292f); Mul3(df, r, len); Add3(m, q, df); p = m; }
        }
    }
    if (wp) cam->f340 = p;
    if (wq) cam->f330 = q;
    cam->f410++;
}
