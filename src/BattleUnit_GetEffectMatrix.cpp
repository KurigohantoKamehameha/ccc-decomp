#include "game/battle.h"
#include "game/vec.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
struct __attribute__((aligned(16))) M4 { Vec4 x, y, z, w; M4() {} M4(const M4 *p) { if (p) { x = p->x; y = p->y; z = p->z; w = p->w; } } };
struct BattleUnitView : BattleUnit {
    char *Md() const { return ((char *)actor) + 0x3F0; }
    int Id() const { return kind; }
};
extern "C" {
extern const M4 g_IdentityMatrix; int rand(void); int Chara_GetKind(void *); void Model_GetWorldMatrixById(void *, int, M4 *); void Vec3_NormalizeXZ(const V *, V *); float Vec3_GetYaw(const V *);
M4 *sceVfpuMatrix4RotY(M4 *, const M4 *, float); M4 *sceVfpuMatrix4RotX(M4 *, const M4 *, float);
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *); float Vfpu_Sqrtf(float); void Vec3_RotateAxis(V *, const V *, const V *, float);
}
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } float F() { return (float)Next() * (1.0f / 32768.0f); } };
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; const V *q = &b; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(V &o, const V &a, const V &b) { V r; const V *q = &b; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void NrmTo(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
inline float Sq(float a) { return a * a; }
inline float Len(const V &d) { return Vfpu_Sqrtf(Sq(d.x) + Sq(d.y) + Sq(d.z)); }
inline void Zx(V &d, const M4 &m) { float x = m.z.x, y = m.z.y, z = m.z.z; d.x = x; d.y = y; d.z = z; }
inline void Wx(V &d, const M4 &m) { float x = m.w.x, y = m.w.y, z = m.w.z; d.x = x; d.y = y; d.z = z; }
inline void PutL(M4 &m, const V &d) { float x = d.x, y = d.y, z = d.z; m.w.x = x; m.w.y = y; m.w.z = z; }
inline void Put(M4 &m, const V &d) { m.w.x = d.x; m.w.y = d.y; m.w.z = d.z; }
inline int Bn(int n) { return n + 0xCD; }
inline void Rp(V *o, const V &a, const V &ax, float g) { Vec3_RotateAxis(o, &a, &ax, g); }
inline void Bone(BattleUnitView *u, int b, M4 *m) { Model_GetWorldMatrixById(((char *)u->actor) + 0x3F0, b, m); }
inline void Mh2(V &o, const V &a, float k) { V r; const V *q = &a; k = k * 0.5f; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
extern "C" M4 BattleUnit_GetEffectMatrix(BattleUnitView *unit, int kind, V *out)
{
    M4 m = g_IdentityMatrix;
if (out) { V z(0.0f, 0.0f, 0.0f); *out = z; }
    int fl = 0;
    switch (kind) {
    case 0: Bone(unit, 0, &m); fl = 1; break;
    case 1: if (Chara_GetKind(((char *)unit->actor)) != 2) Bone(unit, 4, &m); else Bone(unit, 0x385, &m); fl = 1; break;
    case 2: Bone(unit, 0x1F4, &m); fl = 1; break;
    case 3: Bone(unit, 0x258, &m); fl = 1; break;
    case 4: case 0xB: case 0xC: {
        V t, n, d, p, r;
        Bone(unit, 0, &m); Zx(d, m); V *dp = &d; if (out) { V e; Vec3_NormalizeXZ(&d, &e); out->y = Vec3_GetYaw(&e); }
        if (Chara_GetKind(((char *)unit->actor)) != 2) Bone(unit, 2, &m); else Bone(unit, 0x384, &m);
        int k = unit->Id();
        if (k == 0x57 || k == 0x58 || k == 0x59 || k == 0x5A || k == 0x5B) m.w.y += 0.5f;
        V *pp = &p, *rp = &r;
        Wx(p, m);
        float len = kind != 0xC ? 0.25f : 0.0f;
        Vec3_NormalizeXZ(&d, &n);
        Mul(t, n, len); Add(r, p, t);
        if (kind == 0xB) {
            V c, f, q; Rn g; float a = g.F() + -0.5f; float b = g.F() * 0.6f + -0.3f;
            V up(0.0f, 1.0f, 0.0f); V side; V *ps = &side;
            Sub(c, *rp, *pp); Rp(ps, c, up, 90.0f);
            NrmTo(q, *ps); Mul(f, q, a); r += f; r.y += b;
        }
        Put(m, r);
        break; }
    case 5: case 0x23:
        Bone(unit, 0x12C, &m); fl = 1;
        if (kind == 0x23) {
            V p; V *pp = &p; Wx(p, m); m.w.x = m.w.y = m.w.z = 0.0f;
            if (unit->Id() == 9) m = M4(sceVfpuMatrix4RotY(&m, &m, 1.57079637f));
            else if (unit->Id() == 0xC) m = M4(sceVfpuMatrix4RotY(&m, &m, 1.57079637f));
            else m = M4(sceVfpuMatrix4RotX(&m, &m, 1.57079637f));
            PutL(m, p);
        }
        break;
    case 6: case 0x24:
        Bone(unit, 0x12D, &m); fl = 1;
        if (kind == 0x24) {
            V p; Wx(p, m); m.w.x = m.w.y = m.w.z = 0.0f;
            m = M4(sceVfpuMatrix4RotY(&m, &m, -1.57079637f));
            Put(m, p);
        }
        break;
    case 7: {
        V t, n, d;
        Bone(unit, 0, &m); Zx(d, m); V *dp = &d; if (out) { V e; Vec3_NormalizeXZ(dp, &e); out->y = Vec3_GetYaw(&e); }
        if (Chara_GetKind(((char *)unit->actor)) != 2) Bone(unit, 2, &m); else Bone(unit, 0x384, &m);
        if (unit->Id() == 0x57 || unit->Id() == 0x58 || unit->Id() == 0x59 || unit->Id() == 0x5A || unit->Id() == 0x5B) m.w.y += 0.5f;
        float len = unit->Id() == 0x72 ? 2.0f : 1.0f;
        if (unit->Id() == 0x70 || unit->Id() == 0x71 || unit->Id() == 0x72 || unit->Id() == 0x73 || unit->Id() == 0x74 || unit->Id() == 0x5C || unit->Id() == 0x5D || unit->Id() == 0x5E || unit->Id() == 0x5F || unit->Id() == 0x60) len = 2.0f;
        V p(m.w.x, m.w.y, m.w.z);
        Vec3_NormalizeXZ(dp, &n);
        Mul(t, n, len); V r = p + t;
        Put(m, r);
        break; }
    case 8: {
        if (Chara_GetKind(((char *)unit->actor)) != 2) Bone(unit, 2, &m); else Bone(unit, 0x384, &m);
        V c, f, q; M4 m2 = g_IdentityMatrix; BattleUnitView *o = (BattleUnitView *)unit->foe;
        if (Chara_GetKind(((char *)o->actor)) != 2) Bone((BattleUnitView *)unit->foe, 2, &m2); else Bone((BattleUnitView *)unit->foe, 0x384, &m2);
        V a, b, d; Wx(a, m); Wx(b, m2); Sub(d, a, b);
        float len = Len(d);
        NrmTo(q, d); Mh2(f, q, len); Add(c, b, f); a = c;
        m.w.x = a.x; m.w.y = 0.0f; m.w.z = a.z;
        if (out) { V e, h; Sub(h, b, a); Vec3_NormalizeXZ(&h, &e); out->y = Vec3_GetYaw(&e); }
        break; }
    case 9: Bone(unit, 8, &m); fl = 1; break;
    case 0xA: Bone(unit, 0xC, &m); fl = 1; break;
    case 0xD: case 0xE: case 0xF: case 0x10: {
        V t, n, d;
        m = (*(M4 *)unit->effectMatrix); Zx(d, m); if (out) { V e; Vec3_NormalizeXZ(&d, &e); out->y = Vec3_GetYaw(&e); }
        V p(m.w.x, m.w.y, m.w.z);
        float len = kind == 0xD || kind == 0x10 ? -0.717859983f : -0.752210021f;
        float h = kind == 0xD || kind == 0x10 ? 1.27844f : 1.63084996f;
        float w = kind == 0xD || kind == 0x10 ? 1.0f : 0.337769985f;
        float v = kind == 0xF || kind == 0x10 ? -w : w;
        Vec3_NormalizeXZ(&d, &n);
        V r; Mul(t, n, len); Add(r, p, t); V *rp = &r;
        { V c, f, q; V up(0.0f, 1.0f, 0.0f); V side; V *ps = &side;
        Sub(c, *rp, p); Rp(ps, c, up, -90.0f);
        NrmTo(q, *ps); Mul(f, q, v); r += f; r.y = h; }
        Put(m, r);
        break; }
    case 0x11: case 0x12: case 0x13: {
        V t, n, d;
        m = (*(M4 *)unit->effectMatrix); Zx(d, m); if (out) { V e; Vec3_NormalizeXZ(&d, &e); out->y = Vec3_GetYaw(&e); }
        V p(m.w.x, m.w.y, m.w.z);
        float len = 0.0f, h = 0.0f, w = 0.0f;
        if (kind == 0x11) { w = 1.31355f; h = 1.75331998f; len = 28.7700195f; }
        else if (kind == 0x12) { w = 0.265500009f; h = 2.81262994f; len = 28.7191906f; }
        else if (kind == 0x13) { w = -0.807500005f; h = 1.84503996f; len = 28.7780895f; }
        Vec3_NormalizeXZ(&d, &n);
        Mul(t, n, len); V r = p + t; V *rp = &r;
        { V c, f, q; V up(0.0f, 1.0f, 0.0f); V side; V *ps = &side;
        Sub(c, *rp, p); Rp(ps, c, up, -90.0f);
        NrmTo(q, *ps); Mul(f, q, w); r += f; r.y = h; }
        Put(m, r);
        break; }
    case 0x14: Bone(unit, 0x12C, &m); fl = 1; break;
    case 0x15: Bone(unit, 0x12D, &m); fl = 1; break;
    case 0x16: Bone(unit, 0x12E, &m); fl = 1; break;
    case 0x17: Bone(unit, 0x12F, &m); fl = 1; break;
    case 0x18: Bone(unit, 0x131, &m); fl = 1; break;
    case 0x19: {
        V t, n, q, d;
        Bone(unit, 0, &m); Zx(d, m); if (out) { V e; Vec3_NormalizeXZ(&d, &e); out->y = Vec3_GetYaw(&e); }
        Bone(unit, 8, &m); V p(m.w.x, m.w.y, m.w.z);
        Vec3_NormalizeXZ(&d, &n); Mul(t, n, 1.5f); V r = p + t; V *rp = &r;
        Rn g; float a = g.F() * 2.4f + -1.2f; float b = g.F() * 1.7f + -0.5f;
        V up(0.0f, 1.0f, 0.0f); V side; V *ps = &side;
        Sub(n, *rp, p); Rp(ps, n, up, 90.0f);
        NrmTo(q, *ps); Mul(t, q, a); r += t; r.y += b;
        Put(m, r);
        break; }
    case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: {
        V t, n, d;
        Bone(unit, 0, &m); Zx(d, m);
        Model_GetWorldMatrixById(unit->Md(), Bn(kind - 0x1A), &m); fl = 1; V p(m.w.x, m.w.y, m.w.z);
        Vec3_NormalizeXZ(&d, &n); Mul(t, n, 1.0f); V r = p + t;
        Put(m, r);
        break; }
    case 0x22: {
        V t, n, d;
        Bone(unit, 0, &m); Zx(d, m); V *dp = &d; if (out) { V e; Vec3_NormalizeXZ(dp, &e); out->y = Vec3_GetYaw(&e); }
        if (Chara_GetKind(((char *)unit->actor)) != 2) Bone(unit, 2, &m); else Bone(unit, 0x384, &m);
        V p(m.w.x, 0.0f, m.w.z);
        Vec3_NormalizeXZ(dp, &n); Mul(t, n, -1.0f); V r = p + t;
        m.w.x = r.x; m.w.y = 0.3f; m.w.z = r.z;
        break; }
    case 0x21: break;
    }
    if (out && fl) { V e, h; Zx(h, m); Vec3_NormalizeXZ(&h, &e); out->y = Vec3_GetYaw(&e); }
    return m;
}
