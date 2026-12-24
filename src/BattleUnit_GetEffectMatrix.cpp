#include "game/battle.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/model_funcs.h"
#include "game/libc_funcs.h"
#include "game/chara_funcs.h"

struct __attribute__((aligned(16))) M4 {
    Vec4 x, y, z, w;

    M4() {}

    M4(const M4 *p)
    {
        if (p) {
            x = p->x;
            y = p->y;
            z = p->z;
            w = p->w;
        }
    }
};

struct BattleUnitView : BattleUnit {
    char *Md() const { return ((char *)actor) + 0x3F0; }

    int Id() const { return kind; }
};

extern "C" {
extern const M4 g_IdentityMatrix;
void Vec3_NormalizeXZ(const Pos3W *, Pos3W *);
float Vec3_GetYaw(const Pos3W *);
M4 *sceVfpuMatrix4RotY(M4 *, const M4 *, float);
M4 *sceVfpuMatrix4RotX(M4 *, const M4 *, float);
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
void Vfpu_Vec3Normalize(Pos3W *, const Pos3W *);
float Vfpu_Sqrtf(float);
void Vec3_RotateAxis(Pos3W *, const Pos3W *, const Pos3W *, float);
}

struct Rn {
    unsigned int s;

    Rn() : s(rand()) {}

    unsigned short Next()
    {
        s = s * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }

    float F() { return (float)Next() * (1.0f / 32768.0f); }
};

inline void Copy(Pos3W &o, const Pos3W &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline Pos3W operator-(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
    return o;
}

inline Pos3W operator+(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    const Pos3W *q = &b;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
    return o;
}

inline Pos3W operator*(const Pos3W &a, float k)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
    return o;
}

inline void Sub(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    const Pos3W *q = &b;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
}

inline void Scale(Pos3W &o, const Pos3W &a, float k)
{
    Pos3W r;
    const Pos3W *q = &a;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void NrmTo(Pos3W &o, const Pos3W &a)
{
    Pos3W r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline void operator+=(Pos3W &a, const Pos3W &b)
{
    Pos3W n;
    Pos3W *p = &n;
    Add(n, a, b);
    a = n;
}

inline float LengthSquared(float a)
{
    return a * a;
}

inline float Length(const Pos3W &d)
{
    return Vfpu_Sqrtf(LengthSquared(d.x) + LengthSquared(d.y) + LengthSquared(d.z));
}

inline void Zx(Pos3W &d, const M4 &m)
{
    float x = m.z.x, y = m.z.y, z = m.z.z;
    d.x = x;
    d.y = y;
    d.z = z;
}

inline void Wx(Pos3W &d, const M4 &m)
{
    float x = m.w.x, y = m.w.y, z = m.w.z;
    d.x = x;
    d.y = y;
    d.z = z;
}

inline void PutL(M4 &m, const Pos3W &d)
{
    float x = d.x, y = d.y, z = d.z;
    m.w.x = x;
    m.w.y = y;
    m.w.z = z;
}

inline void Put(M4 &m, const Pos3W &d)
{
    m.w.x = d.x;
    m.w.y = d.y;
    m.w.z = d.z;
}

inline int Bn(int n)
{
    return n + 0xCD;
}

inline void Rp(Pos3W *o, const Pos3W &a, const Pos3W &ax, float g)
{
    Vec3_RotateAxis(o, &a, &ax, g);
}

inline void Bone(BattleUnitView *u, int b, M4 *m)
{
    Model_GetWorldMatrixById((Model *)(((char *)u->actor) + 0x3F0), b, m);
}

inline void Mh2(Pos3W &o, const Pos3W &a, float k)
{
    Pos3W r;
    const Pos3W *q = &a;
    k = k * 0.5f;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

extern "C" M4 BattleUnit_GetEffectMatrix(BattleUnitView *unit, int kind, Pos3W *out)
{
    M4 m = g_IdentityMatrix;
    if (out) {
        Pos3W z(0.0f, 0.0f, 0.0f);
        *out = z;
    }
    int fl = 0;
    switch (kind) {
    case 0:
        Bone(unit, 0, &m);
        fl = 1;
        break;
    case 1:
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 4, &m);
        else
            Bone(unit, 0x385, &m);
        fl = 1;
        break;
    case 2:
        Bone(unit, 0x1F4, &m);
        fl = 1;
        break;
    case 3:
        Bone(unit, 0x258, &m);
        fl = 1;
        break;
    case 4:
    case 0xB:
    case 0xC: {
        Pos3W t, n, d, p, r;
        Bone(unit, 0, &m);
        Zx(d, m);
        Pos3W *dp = &d;
        if (out) {
            Pos3W e;
            Vec3_NormalizeXZ(&d, &e);
            out->y = Vec3_GetYaw(&e);
        }
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 2, &m);
        else
            Bone(unit, 0x384, &m);
        int k = unit->Id();
        if (k == 0x57 || k == 0x58 || k == 0x59 || k == 0x5A || k == 0x5B)
            m.w.y += 0.5f;
        Pos3W *pp = &p, *rp = &r;
        Wx(p, m);
        float len = kind != 0xC ? 0.25f : 0.0f;
        Vec3_NormalizeXZ(&d, &n);
        Scale(t, n, len);
        Add(r, p, t);
        if (kind == 0xB) {
            Pos3W c, f, q;
            Rn g;
            float a = g.F() + -0.5f;
            float b = g.F() * 0.6f + -0.3f;
            Pos3W up(0.0f, 1.0f, 0.0f);
            Pos3W side;
            Pos3W *ps = &side;
            Sub(c, *rp, *pp);
            Rp(ps, c, up, 90.0f);
            NrmTo(q, *ps);
            Scale(f, q, a);
            r += f;
            r.y += b;
        }
        Put(m, r);
        break;
    }
    case 5:
    case 0x23:
        Bone(unit, 0x12C, &m);
        fl = 1;
        if (kind == 0x23) {
            Pos3W p;
            Pos3W *pp = &p;
            Wx(p, m);
            m.w.x = m.w.y = m.w.z = 0.0f;
            if (unit->Id() == 9)
                m = M4(sceVfpuMatrix4RotY(&m, &m, 1.57079637f));
            else if (unit->Id() == 0xC)
                m = M4(sceVfpuMatrix4RotY(&m, &m, 1.57079637f));
            else
                m = M4(sceVfpuMatrix4RotX(&m, &m, 1.57079637f));
            PutL(m, p);
        }
        break;
    case 6:
    case 0x24:
        Bone(unit, 0x12D, &m);
        fl = 1;
        if (kind == 0x24) {
            Pos3W p;
            Wx(p, m);
            m.w.x = m.w.y = m.w.z = 0.0f;
            m = M4(sceVfpuMatrix4RotY(&m, &m, -1.57079637f));
            Put(m, p);
        }
        break;
    case 7: {
        Pos3W t, n, d;
        Bone(unit, 0, &m);
        Zx(d, m);
        Pos3W *dp = &d;
        if (out) {
            Pos3W e;
            Vec3_NormalizeXZ(dp, &e);
            out->y = Vec3_GetYaw(&e);
        }
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 2, &m);
        else
            Bone(unit, 0x384, &m);
        if (unit->Id() == 0x57 || unit->Id() == 0x58 || unit->Id() == 0x59 || unit->Id() == 0x5A || unit->Id() == 0x5B)
            m.w.y += 0.5f;
        float len = unit->Id() == 0x72 ? 2.0f : 1.0f;
        if (unit->Id() == 0x70 || unit->Id() == 0x71 || unit->Id() == 0x72 || unit->Id() == 0x73 ||
            unit->Id() == 0x74 || unit->Id() == 0x5C || unit->Id() == 0x5D || unit->Id() == 0x5E ||
            unit->Id() == 0x5F || unit->Id() == 0x60)
            len = 2.0f;
        Pos3W p(m.w.x, m.w.y, m.w.z);
        Vec3_NormalizeXZ(dp, &n);
        Scale(t, n, len);
        Pos3W r = p + t;
        Put(m, r);
        break;
    }
    case 8: {
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 2, &m);
        else
            Bone(unit, 0x384, &m);
        Pos3W c, f, q;
        M4 m2 = g_IdentityMatrix;
        BattleUnitView *o = (BattleUnitView *)unit->foe;
        if (Chara_GetKind(o->actor) != 2)
            Bone((BattleUnitView *)unit->foe, 2, &m2);
        else
            Bone((BattleUnitView *)unit->foe, 0x384, &m2);
        Pos3W a, b, d;
        Wx(a, m);
        Wx(b, m2);
        Sub(d, a, b);
        float len = Length(d);
        NrmTo(q, d);
        Mh2(f, q, len);
        Add(c, b, f);
        a = c;
        m.w.x = a.x;
        m.w.y = 0.0f;
        m.w.z = a.z;
        if (out) {
            Pos3W e, h;
            Sub(h, b, a);
            Vec3_NormalizeXZ(&h, &e);
            out->y = Vec3_GetYaw(&e);
        }
        break;
    }
    case 9:
        Bone(unit, 8, &m);
        fl = 1;
        break;
    case 0xA:
        Bone(unit, 0xC, &m);
        fl = 1;
        break;
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10: {
        Pos3W t, n, d;
        m = (*(M4 *)unit->effectMatrix);
        Zx(d, m);
        if (out) {
            Pos3W e;
            Vec3_NormalizeXZ(&d, &e);
            out->y = Vec3_GetYaw(&e);
        }
        Pos3W p(m.w.x, m.w.y, m.w.z);
        float len = kind == 0xD || kind == 0x10 ? -0.717859983f : -0.752210021f;
        float h = kind == 0xD || kind == 0x10 ? 1.27844f : 1.63084996f;
        float w = kind == 0xD || kind == 0x10 ? 1.0f : 0.337769985f;
        float v = kind == 0xF || kind == 0x10 ? -w : w;
        Vec3_NormalizeXZ(&d, &n);
        Pos3W r;
        Scale(t, n, len);
        Add(r, p, t);
        Pos3W *rp = &r;
        {
            Pos3W c, f, q;
            Pos3W up(0.0f, 1.0f, 0.0f);
            Pos3W side;
            Pos3W *ps = &side;
            Sub(c, *rp, p);
            Rp(ps, c, up, -90.0f);
            NrmTo(q, *ps);
            Scale(f, q, v);
            r += f;
            r.y = h;
        }
        Put(m, r);
        break;
    }
    case 0x11:
    case 0x12:
    case 0x13: {
        Pos3W t, n, d;
        m = (*(M4 *)unit->effectMatrix);
        Zx(d, m);
        if (out) {
            Pos3W e;
            Vec3_NormalizeXZ(&d, &e);
            out->y = Vec3_GetYaw(&e);
        }
        Pos3W p(m.w.x, m.w.y, m.w.z);
        float len = 0.0f, h = 0.0f, w = 0.0f;
        if (kind == 0x11) {
            w = 1.31355f;
            h = 1.75331998f;
            len = 28.7700195f;
        } else if (kind == 0x12) {
            w = 0.265500009f;
            h = 2.81262994f;
            len = 28.7191906f;
        } else if (kind == 0x13) {
            w = -0.807500005f;
            h = 1.84503996f;
            len = 28.7780895f;
        }
        Vec3_NormalizeXZ(&d, &n);
        Scale(t, n, len);
        Pos3W r = p + t;
        Pos3W *rp = &r;
        {
            Pos3W c, f, q;
            Pos3W up(0.0f, 1.0f, 0.0f);
            Pos3W side;
            Pos3W *ps = &side;
            Sub(c, *rp, p);
            Rp(ps, c, up, -90.0f);
            NrmTo(q, *ps);
            Scale(f, q, w);
            r += f;
            r.y = h;
        }
        Put(m, r);
        break;
    }
    case 0x14:
        Bone(unit, 0x12C, &m);
        fl = 1;
        break;
    case 0x15:
        Bone(unit, 0x12D, &m);
        fl = 1;
        break;
    case 0x16:
        Bone(unit, 0x12E, &m);
        fl = 1;
        break;
    case 0x17:
        Bone(unit, 0x12F, &m);
        fl = 1;
        break;
    case 0x18:
        Bone(unit, 0x131, &m);
        fl = 1;
        break;
    case 0x19: {
        Pos3W t, n, q, d;
        Bone(unit, 0, &m);
        Zx(d, m);
        if (out) {
            Pos3W e;
            Vec3_NormalizeXZ(&d, &e);
            out->y = Vec3_GetYaw(&e);
        }
        Bone(unit, 8, &m);
        Pos3W p(m.w.x, m.w.y, m.w.z);
        Vec3_NormalizeXZ(&d, &n);
        Scale(t, n, 1.5f);
        Pos3W r = p + t;
        Pos3W *rp = &r;
        Rn g;
        float a = g.F() * 2.4f + -1.2f;
        float b = g.F() * 1.7f + -0.5f;
        Pos3W up(0.0f, 1.0f, 0.0f);
        Pos3W side;
        Pos3W *ps = &side;
        Sub(n, *rp, p);
        Rp(ps, n, up, 90.0f);
        NrmTo(q, *ps);
        Scale(t, q, a);
        r += t;
        r.y += b;
        Put(m, r);
        break;
    }
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20: {
        Pos3W t, n, d;
        Bone(unit, 0, &m);
        Zx(d, m);
        Model_GetWorldMatrixById((Model *)unit->Md(), Bn(kind - 0x1A), &m);
        fl = 1;
        Pos3W p(m.w.x, m.w.y, m.w.z);
        Vec3_NormalizeXZ(&d, &n);
        Scale(t, n, 1.0f);
        Pos3W r = p + t;
        Put(m, r);
        break;
    }
    case 0x22: {
        Pos3W t, n, d;
        Bone(unit, 0, &m);
        Zx(d, m);
        Pos3W *dp = &d;
        if (out) {
            Pos3W e;
            Vec3_NormalizeXZ(dp, &e);
            out->y = Vec3_GetYaw(&e);
        }
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 2, &m);
        else
            Bone(unit, 0x384, &m);
        Pos3W p(m.w.x, 0.0f, m.w.z);
        Vec3_NormalizeXZ(dp, &n);
        Scale(t, n, -1.0f);
        Pos3W r = p + t;
        m.w.x = r.x;
        m.w.y = 0.3f;
        m.w.z = r.z;
        break;
    }
    case 0x21:
        break;
    }
    if (out && fl) {
        Pos3W e, h;
        Zx(h, m);
        Vec3_NormalizeXZ(&h, &e);
        out->y = Vec3_GetYaw(&e);
    }
    return m;
}
