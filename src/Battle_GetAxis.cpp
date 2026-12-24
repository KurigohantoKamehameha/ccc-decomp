#include "game/vec.h"
#include "game/actor.h"
extern "C" float Vfpu_Sqrtf(float);
struct __attribute__((aligned(16))) V { float x, y, z; int w; float Len() const { return Vfpu_Sqrtf(x * x + y * y + z * z); } V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
}
struct Fv { float v[3]; };
inline float LenV(const V &d) { float x = d.x, y = d.y, z = d.z; return Vfpu_Sqrtf(x * x + y * y + z * z); }
inline void Zr(V &v) { v.x = v.y = v.z = 0.0f; }
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { const V *q = &a; V r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Div(V &o, const V &a, float k) { const V *q = &a; V r; Vfpu_Vec3Scale(&r, q, 1.0f / k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void AddEq(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
struct Unit; struct __attribute__((aligned(16))) Mtx { float m[3][4]; V pos; void Bn(Unit *u); void Get(V *o) const { o->x = pos.x; o->y = pos.y; o->z = pos.z; } };

struct Mtx; struct Unit { Actor *actor; char p[0x14]; int kind; };
struct Ls { Unit *u[4]; Unit *Raw(int i) const { return u[i]; } Unit *&operator[](int i) { return u[i]; } const Unit *Cr(int i) const { return u[i]; } };
struct Battle { char p[0xF4]; Ls units; };
extern "C" { void Model_GetWorldMatrixById(void *, int, Mtx *); float Vfpu_Sqrtf(float); }
inline void MulH(V &o, const V &a, float k) { float j = k * 0.5f; V r; Vfpu_Vec3Scale(&r, &a, j); Copy(o, r); }
inline void Set3(V &o, V p) { o.x = p.x; o.y = p.y; o.z = p.z; }
inline float Sq(float x) { return x * x; }
inline void SubP(V *o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); o->x = r.x; o->y = r.y; o->z = r.z; }
inline float LenA(const V *v) { float x = v->x, y = v->y, z = v->z; return Vfpu_Sqrtf(x * x + y * y + z * z); }
inline float LenB(const V &v) { float s = v.x * v.x; s += v.y * v.y; s += v.z * v.z; return Vfpu_Sqrtf(s); }
inline float Len2(float x, float y, float z) { return Vfpu_Sqrtf(x * x + y * y + z * z); }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline void Bone(Unit *u, Mtx &m) { if (!u) { m.pos.x = m.pos.y = m.pos.z = 0.0f; } else Model_GetWorldMatrixById(((char *)&u->actor->resource), 0, &m); }
inline void Bn2(Unit *u, Mtx *m) { if (!u) { m->pos.x = m->pos.y = m->pos.z = 0.0f; } else Model_GetWorldMatrixById(((char *)&u->actor->resource), 0, m); }
inline Unit *At(Unit **u, int i) { return u[i]; }
inline void Gb(Unit **us, int i, Mtx &m) { Unit *u = us[i]; if (!u) { m.pos.x = m.pos.y = m.pos.z = 0.0f; } else Model_GetWorldMatrixById(((char *)&u->actor->resource), 0, &m); }
inline void Mtx::Bn(Unit *u) { if (!u) { pos.x = pos.y = pos.z = 0.0f; } else Model_GetWorldMatrixById(((char *)&u->actor->resource), 0, this); }
inline bool Kd(Unit *u) { int k = u->kind; if (k == 0x70 || k == 0x71 || k == 0x72 || k == 0x73 || k == 0x74) return true; return false; }
inline V &Bo(Unit *u, Mtx &m) { Bone(u, m); return m.pos; }
inline V SubV(const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); return r; }
inline void SubC(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); o.x = ((Fv *)&r)->v[0]; o.y = ((Fv *)&r)->v[1]; o.z = ((Fv *)&r)->v[2]; }
inline float LenC(const V &d) { float x = d.x * d.x, y = d.y * d.y, z = d.z * d.z; return Vfpu_Sqrtf(x + y + z); }
inline float Dot(const V &a, const V &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline void Get(V &o, Unit *u, Mtx &m) { Bone(u, m); Copy(o, m.pos); }
inline void GetB(V &o, Battle *b, int i, Mtx &m) { Unit *u = b->units.u[i]; Bone(u, m); Copy(o, m.pos); }
inline void GetL(V &o, Ls &b, int i, Mtx &m) { Unit *u = b.u[i]; Bone(u, m); Copy(o, m.pos); }
inline void GetU(V &o, Unit **b, int i, Mtx &m) { Unit *u = b[i]; Bone(u, m); Copy(o, m.pos); }
inline Unit *Ubp(Battle *b, int i) { return b->units.u[i]; }
inline Unit *Uls(Ls *b, int i) { return b->u[i]; }
inline Unit *Uls2(Unit **b, int i) { return b[i]; }
inline Unit *Uck(Unit **b, int i) { if (i < 0 || i >= 4) return 0; return b[i]; }
struct Bt2 { char p[0xF4]; Unit *u[4]; Unit *At(int i) { return u[i]; } };
extern "C" void Battle_GetAxis(Battle *battle, V *dir, V *mid)
{
    V sum, half, n; V *ps = &sum;
    Mtx m;
    V p0, p1; V *w0 = &p0;
    Ls &us = battle->units;
    Unit *foe;
int z0 = 0, z1 = 1; Get(p0, Uls2(battle->units.u, 0), m); foe = Uls2(battle->units.u, 1); Get(p1, foe, m);
    V *w1 = &p1; SubC(*dir, *w0, *w1);
    float len = Len(*dir);
    Nrm(n, *dir);
    MulH(half, n, len);
    Add(sum, *w1, half);
    *mid = sum;
    if (foe) {
        int k = foe->kind;
        if (k == 0x70 || k == 0x71 || k == 0x72 || k == 0x73 || k == 0x74) {
            V half2, n2;
            Nrm(n2, *dir);
            Mul(half2, n2, 0.6f);
            AddEq(*mid, half2);
        }
    }
}
