#include "game/vec.h"

struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Track { int end; int n; void *keys; };
struct Anim { Track pos[3]; Track look[3]; Track rot[3]; Track fov; Track roll; int len; int flags; };
struct Cam { int flags; int p4[4]; float fov; int p18[2]; Vec3WA pos; Vec3WA look; int p40[4]; float roll; };
extern "C" {
void CamAnim_SamplePosition(Vec3WA *, Track *, float);
void CamAnim_SampleAngles(Vec3WA *, Track *, float);
float CamAnim_SampleFocalLength(Track *, float);
void Vec3_RotateAxis(Vec3WA *, Vec3WA *, Vec3WA *, float);
void Vfpu_Vec3Add(Vec *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Sub(Vec *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec *, const Vec3WA *);
float Vfpu_Sqrtf(float);
void Vfpu_Mat4Identity(Mat44A *);
void sceVfpuMatrix4RotX(Mat44A *, Mat44A *, float);
void sceVfpuMatrix4RotY(Mat44A *, Mat44A *, float);
void sceVfpuMatrix4RotZ(Mat44A *, Mat44A *, float);
void func_08998BD4(Vec4A *, Mat44A *, Vec4A *);
float atanf(float);
float tanf(float);
void CamAnim_Apply(Anim *a, Cam *c, float *time, Vec3WA *origin, bool loop, float angle);
}
inline void Copy(Vec3WA &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline float Len(const Vec3WA &a) { return Vfpu_Sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
inline float Fov(float f, float k) { f = atanf(35.991871f / (f * 2.0f)) * 2.0f; return atanf(tanf(f * 0.5f) / k) * 2.0f; }
void CamAnim_Apply(Anim *a, Cam *c, float *time, Vec3WA *origin, bool loop, float angle)
{
    Vec3WA p, s, d, n, base, up, dir, rel;
    Vec3WA *pup = &up;
    float len = (float)a->len;
    if (loop) {
        if (len < *time) *time = 0.0f;
    } else {
        if (len < *time) *time = len;
    }
    CamAnim_SamplePosition(&p, a->pos, *time);
    base = p;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    CamAnim_SamplePosition(&d, a->look, *time);
    Add(s, d, *origin);
    Add(p, s, base);
    c->pos = p;
    Sub(d, c->pos, *origin);
    rel = d;
    Vec3_RotateAxis(&d, &rel, &up, angle);
    dir = d;
    Nrm(n, dir);
    Vec3WA *pn = &n; Mul(s, *pn, Len(rel));
    Add(d, *origin, s);
    c->pos = d;
    if (a->flags & 2) {
        Vec3WA q, u, ang;
        Mat44A m;
        Vec4A r, f;
        Vec3WA v;
        CamAnim_SampleAngles(&ang, a->rot, *time);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotX(&m, &m, ang.x * 0.017453292f);
        sceVfpuMatrix4RotY(&m, &m, ang.y * 0.017453292f);
        sceVfpuMatrix4RotZ(&m, &m, ang.z * 0.017453292f);
        float l = -Len(rel); f.x = 0.0f; f.y = 0.0f; f.z = l;
        f.w = 0.0f;
        Vec4A *pf = &f; func_08998BD4(&r, &m, pf);
        float x = r.x, y = r.y, z = r.z; v.x = x; v.y = y; v.z = z;
        Vec3WA *pv = &v; Vec3_RotateAxis(&q, pv, &up, angle);
        dir = q;
        Nrm(u, dir);
        Vec3WA *pu = &u; Add(q, c->pos, *pu);
        c->look = q;
    } else {
        Vec3WA q, u, v, w;
        Vec3WA *pq = &q;
        CamAnim_SamplePosition(&v, a->rot, *time);
        Add(u, v, *origin);
        Add(q, u, base);
        c->look = q;
        Sub(v, c->look, *origin);
        rel = v;
        Vec3_RotateAxis(&v, &rel, &up, angle);
        dir = v;
        Nrm(w, dir);
        Vec3WA *pw = &w; Mul(u, *pw, Len(rel));
        Add(v, *origin, u);
        c->look = v;
    }
    {
        float k = 1.7647059f;
        float f = CamAnim_SampleFocalLength(&a->fov, *time);
        f = atanf(35.991871f / (f * 2.0f)) * 2.0f;
        c->fov = atanf(tanf(f * 0.5f) / k) * 2.0f;
    }
    if (a->flags & 2) {
        Vec3WA ang;
        CamAnim_SampleAngles(&ang, a->rot, *time);
        c->roll = -ang.z;
    } else {
        c->roll = -CamAnim_SampleFocalLength(&a->roll, *time);
    }
    c->flags |= 2;
    c->flags |= 1;
}
