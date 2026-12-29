#include "game/effect.h"
#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/list_funcs.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_globals.h"
#include "game/flag_funcs.h"
#include "game/rng.h"
#include "game/battle_cmd_funcs.h"
#include "game/chara_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"
#include "game/battle_unit.h"
#include "game/model_funcs.h"
#include "game/battle_skills.h"
#include "game/battle_hud_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/libc_funcs.h"
#include "game/vec3_funcs.h"

extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
void Vfpu_Vec3Normalize(Pos3W *, const Pos3W *);
float Vfpu_Sqrtf(float);
}

void BattleUnit_DeleteAllEffects(BattleUnit *unit)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it;
        for (it = unit->effectHandles.begin(); it != unit->effectHandles.end(); it++) {
            UnitEffectHandle e = *it;
            if (EffectSystem_IsAlive((int)(e.effect)))
                Effect_Delete(e.effect);
        }
        List_ClearNoFail_0899FEF8((ListHead *)&unit->effectHandles);
    }
}

struct S1 {
    char pad0[0x8];
    int sound;
    int bone;
    int effect;
    char pad14[0x4];
    int action;
    char pad1C[0x15];
    unsigned char mode;
};

void BattleUnit_StartHitEffect(BattleUnit *battleUnit, void *p1Arg)
{
    int state = (int)battleUnit;
    S1 *p1 = (S1 *)p1Arg;
    BattleUnit_CreateEffect((BattleUnit *)state, p1->effect, p1->bone, p1->sound, p1->mode, 0);
    if (p1->action == -1) {
        return;
    }
    BattleUnit_StartAction((BattleUnit *)state, p1->action);
}

void BattleUnit_UpdateEffects(BattleUnit *unit)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        while (it != unit->effectHandles.end()) {
            UnitEffectHandle e = *it;
            if ((unsigned int)e.flags & 2)
                BattleUnit_PlaceEffect(unit, e.effect, e.bone, -1, e.sound);
            if (!EffectSystem_IsAlive((int)(e.effect)))
                it = unit->effectHandles.erase(it);
            else
                ++it;
        }
    }
}

void BattleUnit_CreateEffect(BattleUnit *unit, int id, int slot, int target, int mode, int flags)
{
    if (unit->effectHandles.size() >= 20 && id != -1) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        UnitEffectHandle oldest = *it;
        Effect_Delete(oldest.effect);
        unit->effectHandles.erase(it);
    }
    Effect *object = 0;
    if (id != -1)
        object = (Effect *)EffectSystem_Create(id, 1);
    if (object) {
        object->bone = slot;
        object->target = unit->actor;
        UnitEffectHandle event;
        event.effect = object;
        event.bone = slot;
        event.owner = unit;
        if (unit->state == 31 || unit->state == 32)
            event.flags |= 1;
        if (mode == 1) {
            event.flags |= 2;
        } else if (mode == 2) {
            event.flags |= 0x10;
            object->callbackFlags |= g_EffectCallbackAfterFlag;
            object->updateCallback = (void *)EffectBone_MoveParticles;
            object->updateArg = 0;
        } else if (mode == 3) {
            event.flags |= 0x20;
            object->updateCallback = (void *)EffectBone_FollowActor;
            object->updateArg = 0;
        } else if (mode == 4) {
            event.flags |= 0x40;
            object->updateCallback = (void *)EffectBone_Follow;
            object->updateArg = 0;
        } else if (mode == 5) {
            event.flags |= 0x80;
            object->updateCallback = (void *)EffectBone_Place;
            object->updateArg = 0;
        }
        Battle *battle = Battle_Get();
        object = event.effect;
        if (battle) {
            int *actions = battle->actions;
            int action = actions[battle->actionIdx];
            if (action == 9 || action == 10) {
                if ((action == 9 && unit->side != 0) || (action == 10 && unit->side != 1))
                    event.flags |= 8;
            }
        }
        event.flags |= flags;
        event.sound = BattleUnit_PlaceEffect(unit, object, slot, target, -1);
        unit->effectHandles.push_back(event);
    } else if (target != -1) {
        BattleUnit_PlaceEffect(unit, 0, slot, target, -1);
    }
}

void BattleUnit_CreateEffectAt(BattleUnit *unit, int id, int, int flags, float x, float y, float z)
{
    if (unit->effectHandles.size() >= 20 && id != -1) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        UnitEffectHandle oldest = *it;
        Effect_Delete(oldest.effect);
        unit->effectHandles.erase(it);
    }
    Effect *object = 0;
    if (id != -1)
        object = (Effect *)EffectSystem_Create(id, 1);
    if (object) {
        object->bone = -1;
        object->target = 0;
        object->position.x = x;
        object->position.y = y;
        object->position.z = z;
        UnitEffectHandle event;
        event.effect = object;
        event.owner = unit;
        if (unit->state == 31 || unit->state == 32)
            event.flags |= 1;
        Battle *battle = Battle_Get();
        if (battle) {
            int *actions = battle->actions;
            int action = actions[battle->actionIdx];
            if (action == 9 || action == 10) {
                if ((action == 9 && unit->side != 0) || (action == 10 && unit->side != 1))
                    event.flags |= 8;
            }
        }
        event.flags |= flags;
        event.sound = -1;
        unit->effectHandles.push_back(event);
    }
}

void BattleUnit_DeleteEffects(BattleUnit *unit, int mask)
{
    if (unit->effectHandles.size()) {
        if (!mask) {
            BattleUnit_DeleteAllEffects(unit);
        } else {
            List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
            while (it != unit->effectHandles.end()) {
                UnitEffectHandle event = *it;
                int remove = 0;
                if ((mask & 1) && (event.flags & 1) && EffectSystem_IsAlive((int)event.effect))
                    remove = 1;
                if ((mask & 4) && (event.flags & 4) && EffectSystem_IsAlive((int)event.effect))
                    remove = 1;
                if ((mask & 8) && (event.flags & 8) && EffectSystem_IsAlive((int)event.effect))
                    remove = 1;
                if ((mask & 0x100) && (event.flags & 0x100) && EffectSystem_IsAlive((int)event.effect))
                    remove = 1;
                if (remove) {
                    Effect_Delete(event.effect);
                    it = unit->effectHandles.erase(it);
                } else {
                    it++;
                }
            }
        }
    }
}

inline void SetVisible(Effect *effect, bool on)
{
    effect->flags = (effect->flags & ~EFFECT_VISIBLE) | ((on & 1) << 10);
}

void BattleUnit_ShowEffects(BattleUnit *unit, int mask, int on)
{
    if (unit->effectHandles.size()) {
        List<UnitEffectHandle>::iterator it = unit->effectHandles.begin();
        while (it != unit->effectHandles.end()) {
            UnitEffectHandle event = *it;
            int selected = 0;
            if (!mask) {
                selected = 1;
            } else {
                if ((mask & 1) && (event.flags & 1) && EffectSystem_IsAlive((int)event.effect))
                    selected = 1;
                if ((mask & 4) && (event.flags & 4) && EffectSystem_IsAlive((int)event.effect))
                    selected = 1;
                if ((mask & 8) && (event.flags & 8) && EffectSystem_IsAlive((int)event.effect))
                    selected = 1;
                if ((mask & 0x100) && (event.flags & 0x100) && EffectSystem_IsAlive((int)event.effect))
                    selected = 1;
            }
            if (selected)
                SetVisible(event.effect, on);
            ++it;
        }
    }
}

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

inline char *Md(const BattleUnit *self)
{
    return ((char *)self->actor) + 0x3F0;
}

extern "C" {
extern const M4 g_IdentityMatrix;
M4 *sceVfpuMatrix4RotY(M4 *, const M4 *, float);
M4 *sceVfpuMatrix4RotX(M4 *, const M4 *, float);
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

inline void Rp(Pos3W *out, const Pos3W &a, const Pos3W &ax, float g)
{
    Vec3_RotateAxis((Vec3W *)out, (Vec3W *)&a, (Vec3W *)&ax, g);
}

inline void Bone(BattleUnit *unit, int b, M4 *matrix)
{
    Model_GetWorldMatrixById((Model *)(((char *)unit->actor) + 0x3F0), b, matrix);
}

inline void Mh2(Pos3W &o, const Pos3W &a, float k)
{
    Pos3W r;
    const Pos3W *result = &a;
    k = k * 0.5f;
    Vfpu_Vec3Scale(&r, result, k);
    Copy(o, r);
}

extern "C" {
M4 BattleUnit_GetEffectMatrix(BattleUnit *unit, int kind, Pos3W *out)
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
        }
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 2, &m);
        else
            Bone(unit, 0x384, &m);
        int k = unit->GetKind();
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
            if (unit->GetKind() == 9)
                m = M4(sceVfpuMatrix4RotY(&m, &m, 1.57079637f));
            else if (unit->GetKind() == 0xC)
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
        }
        if (Chara_GetKind(unit->actor) != 2)
            Bone(unit, 2, &m);
        else
            Bone(unit, 0x384, &m);
        if (unit->GetKind() == 0x57 || unit->GetKind() == 0x58 || unit->GetKind() == 0x59 || unit->GetKind() == 0x5A ||
            unit->GetKind() == 0x5B)
            m.w.y += 0.5f;
        float len = unit->GetKind() == 0x72 ? 2.0f : 1.0f;
        if (unit->GetKind() == 0x70 || unit->GetKind() == 0x71 || unit->GetKind() == 0x72 || unit->GetKind() == 0x73 ||
            unit->GetKind() == 0x74 || unit->GetKind() == 0x5C || unit->GetKind() == 0x5D || unit->GetKind() == 0x5E ||
            unit->GetKind() == 0x5F || unit->GetKind() == 0x60)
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
        BattleUnit *getEffectMatrixBattleUnit = unit->foe;
        if (Chara_GetKind(getEffectMatrixBattleUnit->actor) != 2)
            Bone(unit->foe, 2, &m2);
        else
            Bone(unit->foe, 0x384, &m2);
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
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
        Model_GetWorldMatrixById((Model *)Md(unit), Bn(kind - 0x1A), &m);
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
            out->y = Vec3_GetYaw((Vec3 *)&e);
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
        out->y = Vec3_GetYaw((Vec3 *)&e);
    }
    return m;
}
}

inline bool Has(EffectGroup *group, int i, int id)
{
    int word, bit;
    Flag_Split(id, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

int BattleUnit_GetEffects(BattleUnit *unit, int *turns, int *vals, int mode, int id)
{
    int n = 0;
    for (int i = 0; i < 2; i++) {
        vals[i] = 0;
        turns[i] = 0;
    }
    if (Has((unit->effects), 0, id)) {
        turns[0] = unit->GetEffectTurns(0, id);
        vals[0] = unit->GetEffectId(0, id);
        n = 1;
    }
    if ((mode == 1 || mode == -1) && Has((unit->effects), 2, id)) {
        turns[n] = unit->GetEffectTurns(2, id);
        vals[n] = unit->GetEffectId(2, id);
        n++;
    }
    if ((mode == 2 || mode == -1) && Has((unit->effects), 1, id)) {
        turns[n] = unit->GetEffectTurns(1, id);
        vals[n] = unit->GetEffectId(1, id);
        n++;
    }
    if ((mode == 3 || mode == -1) && Has((unit->effects), 3, id)) {
        turns[n] = unit->GetEffectTurns(3, id);
        vals[n] = unit->GetEffectId(3, id);
        n++;
    }
    return n;
}

struct CmdRow {
    int v[67];
};

struct Cmds {
    CmdRow c[2];

    int Get(int i, int j)
    {
        const Cmds *t = this;
        return t->c[i].v[j];
    }
};

struct Units {
    BattleUnit *u[4];

    BattleUnit *At2(int i)
    {
        if (i < 0 || i >= 4)
            return 0;
        BattleUnit **p = u;
        p += i;
        return *p;
    }

    BattleUnit *At(int i)
    {
        Units *t = this;
        if (i < 0 || i >= 4)
            return 0;
        return t->u[i];
    }
};

inline bool HasAt(EffectGroup *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline bool Has0(EffectGroup *group, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    unsigned int *p = &group->flags[word];
    int b = bit;
    return (*p & (1 << b)) != 0;
}

inline bool AnyAt(EffectGroup *group, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(group, i, j))
            n++;
    return n > 0;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline bool Bit(BattleUnit *unit, unsigned int m)
{
    return (unit->ailmentFlags & m) != 0;
}

inline BattleUnit *At(Units *units, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return units->u[i];
}

inline BattleUnit *AtP(BattleUnit **p, int i)
{
    return i < 0 || i >= 4 ? 0 : p[i];
}

inline float Boost(int n)
{
    return ((float)(n * n) + 100.0f) / 100.0f;
}

inline int Resist(BattleUnit *unit, int k)
{
    int r = 0;
    switch (k) {
    case 1:
        r = Chara_GetAilmentResist(unit->actor);
        break;
    case 2:
        r = Chara_GetEffectResist2(unit->actor);
        break;
    case 3:
        r = Chara_GetEffectResist3(unit->actor);
        break;
    case 4:
        r = Chara_GetEffectResist4(unit->actor);
        break;
    case 5: {
        int x = Chara_GetEffectResist5(unit->actor);
        if (x == 1)
            r = 0;
        else
            r = 255;
        break;
    }
    }
    return r;
}

int BattleUnit_TryAddEffect(
    BattleUnit *unit, int kind, int power, int cmd, int a4, int turns, int a6, int side, bool snd)
{
    if (kind > 0 || kind < 0x3A) {
        Battle *battle = Battle_Get();
        if (battle && Chara_GetKind(unit->actor)) {
            int pct = 0, grp = 0, res = 0, stat = 0;
            BattleUnit *target = AtP((*(Units *)battle->units).u, side);
            bool immune = false;
            switch (kind) {
            case 0x34:
                grp = 1;
                pct = power;
                stat = 1;
                break;
            case 1:
                if (!(Bit(unit, 0x40)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 2:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 0x2F:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1) || Bit(unit, 2)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 3:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1) || Bit(unit, 2) || Bit(unit, 0x20)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 4:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1) || Bit(unit, 2) || Bit(unit, 0x20) || Bit(unit, 4)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                if (BattleCmd_MatchesFilter(cmd, (*(Cmds *)battle->side).Get(unit->side, battle->actionIdx))) {
                    pct = power;
                    grp = 2;
                    stat = 1;
                } else
                    immune = true;
                break;
            case 9:
                if (BattleCmd_MatchesFilter(cmd, (*(Cmds *)battle->side).Get(unit->side, battle->actionIdx))) {
                    if (unit->stunTurns > 0)
                        immune = true;
                    else if (unit->stunTurns < turns) {
                        pct = power;
                        grp = 3;
                    } else
                        immune = true;
                    stat = 1;
                } else
                    immune = true;
                break;
            case 0xA:
                pct = power;
                grp = 5;
                break;
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0xF:
            case 0x14:
            case 0x15:
            case 0x17:
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x31:
            case 0x32:
            case 0x33:
            case 0x35:
            case 0x36:
            case 0x38:
                res = 1;
                break;
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x16:
                if (BattleCmd_MatchesFilter(cmd, (*(Cmds *)battle->side).Get(unit->side, battle->actionIdx))) {
                    pct = power;
                    grp = 4;
                    stat = 1;
                } else
                    immune = true;
                break;
            }
            if (pct > 0 && !immune && Has0((unit->effects), 0x1F)) {
                res = 0;
                target->hitFlags |= 0x8000;
            } else if (pct > 0 && !immune) {
                int lv = Resist(unit, grp);
                if (lv >= 255) {
                    res = 0;
                    target->hitFlags |= 0x10000;
                } else if (lv <= 0 || pct >= 255)
                    res = 1;
                else {
                    pct = (int)((float)pct * (256.0f - (float)lv) / ((float)Chara_GetLuck(unit->actor) + 256.0f));
                    pct = Clamp(pct, 0, 100);
                    int rate = pct;
                    if (stat) {
                        if (unit->state == 8)
                            rate = (int)((float)pct * 0.5f);
                        if (AnyAt((unit->effects), 0x16) || AnyAt((unit->effects), 0x17)) {
                            float k = (256.0f - (float)BattleUnit_GetDamageCut((Actor *)unit)) / 256.0f;
                            rate = (int)((float)rate * k);
                        }
                    }
                    if (target->kind == CHARA_ARCHER) {
                        float f = (float)rate;
                        float k = Boost(target->chargeLevel);
                        rate = (int)(f * k);
                    };
                    Rng g;
                    res = rate >= g.Next() % 100;
                }
            }
            if (res) {
                int r = BattleUnit_AddEffect(unit, kind, power, cmd, a4, turns, a6, side);
                if (r && snd) {
                    bool play = false;
                    switch (kind) {
                    case 0x34:
                        break;
                    case 1:
                        target->hitFlags |= 0x100;
                        play = true;
                        break;
                    case 2:
                        target->hitFlags |= 8;
                        play = true;
                        break;
                    case 0x2F:
                        play = true;
                        break;
                    case 3:
                        target->hitFlags |= 0x80;
                        play = true;
                        break;
                    case 4:
                        target->hitFlags |= 0x40;
                        play = true;
                        break;
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        target->hitFlags |= 0x200;
                        play = true;
                        break;
                    case 9:
                        target->hitFlags |= 0x400;
                        play = true;
                        break;
                    case 0xA:
                        target->hitFlags |= 0x10;
                        break;
                    case 0xB:
                    case 0xC:
                    case 0xD:
                    case 0xE:
                    case 0xF:
                    case 0x14:
                    case 0x15:
                    case 0x1C:
                        target->hitFlags |= 0x800;
                        break;
                    case 0x10:
                    case 0x11:
                    case 0x12:
                    case 0x13:
                    case 0x16:
                        target->hitFlags |= 0x20;
                        play = true;
                        break;
                    case 0x17:
                    case 0x18:
                    case 0x19:
                    case 0x1A:
                    case 0x1B:
                    case 0x1D:
                    case 0x1E:
                    case 0x1F:
                    case 0x21:
                    case 0x22:
                    case 0x31:
                    case 0x32:
                    case 0x33:
                        target->hitFlags |= 0x1000;
                        break;
                    }
                    if (play) {
                        int p = 0;
                        Sound_PlaySeIndex(g_Sound, 0x23, p, 0, 0x7F, 0x40);
                    }
                }
                return r;
            }
        }
    }
    return 0;
}

int BattleUnit_StartEffect(BattleUnit *unit, int id, int slot, int target, int mode, int cond)
{
    if (slot < 0)
        return 0;
    int result = BattleUnit_CheckCond(unit, cond);
    if (result) {
        BattleUnit_CreateEffect(unit, id, slot, target, mode, 0);
        if (Effect_NeedsUnitMatrix(id, unit->kind))
            Model_GetWorldMatrixById((Model *)&((Actor *)unit->actor)->model, 0, unit->effectMatrix);
    }
    return result;
}

int BattleUnit_StartEffectAt(BattleUnit *unit, int id, int slot, int cond, float x, float y, float z)
{
    int result = BattleUnit_CheckCond(unit, cond);
    if (result) {
        BattleUnit_CreateEffectAt(unit, id, slot, 0, x, y, z);
        if (Effect_NeedsUnitMatrix(id, unit->kind))
            Model_GetWorldMatrixById((Model *)&((Actor *)unit->actor)->model, 0, unit->effectMatrix);
    }
    return result;
}

void BattleUnit_ClearAilment(BattleUnit *unit)
{
    unit->ailmentValue = 0;
    unit->ailmentTurns = 0;
    unit->ailmentKind = 0;
    unit->ailmentFlags = 0;
    unit->ailmentStacks = 1;
    if (unit->side == 0 || unit->side == 1) {
        Battle *battle = Battle_Get();
        if (battle) {
            int n = unit->side;
            for (int i = 0; i < 6; i++)
                battle->side[n].paralyzed[i] = 0;
            if (unit->side == 0)
                battle->extraSkillFlags = 0;
        }
    }
}

static inline int AnyEffects(BattleUnit *unit)
{
    for (int i = 0; i < 7; ++i)
        for (int j = 0; j < 3; ++j)
            if (unit->effects[i].flags[j])
                return 1;
    return 0;
}

void BattleUnit_ClearTurnEffects(BattleUnit *unit)
{
    if (unit->ailmentFlags && (unit->ailmentKind == 1 || unit->ailmentKind == 2)) {
        BattleUnit_ClearAilment(unit);
    }
    if (unit->statusMask) {
        int i = 0;
        for (; i < 4; ++i) {
            if (unit->statusTypes[i] == 1 || unit->statusTypes[i] == 2) {
                unit->status.Clear(i);
                unit->statusValues[i] = 0;
                unit->statusTypes[i] = 0;
            }
        }
    }
    unit->stunTurns = 0;
    BattleUnit_DeleteEffects(unit, 4);
    if (AnyEffects(unit)) {
        int i = 0;
        while (i < 7) {
            for (int j = 0; j < 35; ++j) {
                if (unit->effectTypes[i][j] == 1 || unit->effectTypes[i][j] == 2) {
                    int word, bit;
                    Flag_Split(j, &word, &bit);
                    unit->effects[i].flags[word] &= ~(1u << bit);
                    unit->effectTurns[i][j] = 0;
                    unit->effectAmounts[i][j] = 0;
                    unit->effectTypes[i][j] = 0;
                    unit->effectIds[i][j] = 0;
                }
            }
            ++i;
        }
    }
}

static inline void A1(struct BattleHud *const &c, const int &t, int f)
{
    int a = -1;
    if (f > 0)
        a = f;
    BattleHud_ShowRecovery(c, t, a, -1, 12, 0, 0, 0);
}

static inline void F(struct BattleHud *const &c, const int &t, int s)
{
    int b;
    if (s > 0)
        b = s;
    else
        b = -1;
    BattleHud_ShowRecovery(c, t, -1, b, 12, 0, 0, 0);
}

void BattleUnit_ShowTickResult(BattleUnit *update)
{
    if (!update->hasTickResult)
        return;
    Battle *battle = 0;
    battle = Battle_Get();
    if (!battle)
        return;
    if (update->tickDamage > 0) {
        BattleHud_ShowDamage(battle->hud, update->side, update->tickDamage, 12, 0, 0, 0);
        BattleUnit_StartAction(update->foe, 4);
    }
    int changed = 0;
    if (update->tickMpLoss > 0) {
        A1(battle->hud, update->side, update->tickMpLoss);
        changed = 1;
    } else if (update->tickRecovery >= 1) {
        F(battle->hud, update->side, update->tickRecovery);
        changed = 1;
    }
    if (changed) {
        BattleUnit_CreateEffect((BattleUnit *)update, 0x119000A, 0, 105, 0, 0);
    }
}

inline bool IsStunned(const BattleUnit *unit)
{
    return unit->stunTurns > 0;
}

inline void TakeTurn(BattleUnit *unit)
{
    unit->stunTurns--;
}

inline void Decrement(int &value)
{
    value--;
}

inline void Decrement(unsigned int &value)
{
    value--;
}

void BattleUnit_TickStun(BattleUnit *unit, unsigned char all)
{
    int r = 0;
    const BattleUnit *view = unit;
    if (view->stunTurns > 0) {
        r = 1;
        unit->stunTurns--;
        if (all)
            unit->stunTurns = 0;
    }
    if (r && unit->stunTurns == 0)
        BattleUnit_DeleteEffects(unit, 4);
}
