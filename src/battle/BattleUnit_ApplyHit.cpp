#include "game/battle_movement.h"
#include "game/vec_copy.h"
#include "game/atk_data_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/hit_effects_funcs.h"
#include "game/flag_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"

struct Group {
    unsigned int flags[3];
};
struct BattleUnitView;

struct Res {
    int dmg, action;
    BattleUnitView *src;
    unsigned sound;
    int bone, effect, slot, extra;
};

struct Id {
    int v;
};

inline Id IdM(int a)
{
    Id r;
    r.v = a;
    return r;
}

union Iu {
    int v;
    unsigned u;

    void operator=(int a) { v = a; }
};

struct Sx {
    int x;
};

struct Sa {
    int x;
};

struct Sb {
    int x;
};

struct Sc {
    unsigned x;
};

struct Sd {
    long x;
};

union Ua {
    int x;
    unsigned y;
};

struct Sh {
    unsigned x : 32;
};

struct Bf {
    int x : 32;
};

union Bits {
    Sa sa;
    Sb sb;
    Sc sc;
    Sd sd;
    Ua ua;
    Sh sh;
    Bf bf;
    int v;
    unsigned int u;
    long l;
    unsigned long ul;
    Sx s;

    void Set(int m) { v |= m; }

    void Clear(int m) { v &= ~m; }

    bool Has(unsigned int m) const { return (u & m) != 0; }

    void Set2(int m) { l |= m; }

    void Clear2(int m) { s.x &= ~m; }

    bool Has2(unsigned int m) const { return (u & m) != 0; }
};

struct A {
    int frame, source;
    Bits sound;
    int bone, effect, addsEffect, action;
    Pos3W v;
    unsigned char b30, b31;

    A()
    {
        action = -1;
        addsEffect = -1;
        frame = -1;
        source = 0;
        v = Pos3W(0.0f, 0.0f, 0.0f);
        b30 = 1;
        b31 = 0;
    }
};

struct Contrib {
    int count;
    int turns[2];
    int vals[2];

    Contrib()
    {
        count = 0;
        for (int i = 0; i < 2; i++) {
            vals[i] = 0;
            turns[i] = 0;
        }
    }
};

struct Args {
    BattleUnitView *src, *dst;
    int slot;
    Contrib c0, c1, c2, c3, c4, c5, c6;
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

struct BattleUnitView {
    void *actor;
    BattleUnitView *foe;
    char p8[0xC];
    int side, kind;
    char q[0x120];
    int turnDamage;
    unsigned int ailmentFlags;
    char q3[0x38];
    int stunTurns;
    Group groups[7];
    char q4[0xF50];
    int actionAtk;
    char q5[0x14];
    Bits reactFlags, condFlags;
    int chargeLevel;
    char q6[0x108];
    int damageTotal, hitFlags;
};

inline void Add(BattleUnitView *self, int n)
{
    if (self->chargeLevel < 10) {
        self->chargeLevel += n;
        self->chargeLevel = Clamp(self->chargeLevel, 0, 6);
    }
}

inline bool Has(const BattleUnitView *self, unsigned int m)
{
    return (self->condFlags.v & m) != 0;
}

inline int N1144(const BattleUnitView *self)
{
    return self->chargeLevel;
}

inline void SetF(BattleUnitView *self, int m)
{
    self->condFlags.v |= m;
}

inline void ClF(BattleUnitView *self, int m)
{
    self->condFlags.v &= ~m;
}

inline void Drop(BattleUnitView *self, int m)
{
    if (Has(self, m))
        ClF(self, m);
}

inline void Mv(BattleUnitView *self, int k)
{
    if (k == 1) {
        SetF(self, 1);
        if (Has(self, 2))
            ClF(self, 2);
    } else {
        if (Has(self, 0x40))
            ClF(self, 0x40);
        SetF(self, 2);
    }
}

inline void Mw(BattleUnitView *self, int k)
{
    SetF(self, k);
    switch (k) {
    case 1:
        if (Has(self, 2))
            ClF(self, 2);
        break;
    case 2:
        break;
    }
}

inline void Dr2(BattleUnitView *self, int m)
{
    if (!Has(self, m))
        return;
    ClF(self, m);
}

inline bool Hq(const BattleUnitView *self, unsigned int m)
{
    if (self->condFlags.v & m)
        return true;
    return false;
}

inline void Dr3(BattleUnitView *self, int m)
{
    if (Has(self, m)) {
        ClF(self, m);
        return;
    }
}

inline void St(BattleUnitView *self, int m, bool on)
{
    if (on)
        SetF(self, m);
    else
        ClF(self, m);
}

inline void Sx(BattleUnitView *self, int m)
{
    if (m)
        SetF(self, m);
}

inline void Sy(BattleUnitView *self, int m)
{
    if (m == 0)
        return;
    SetF(self, m);
}

inline bool HasC(const BattleUnitView *self, unsigned int m)
{
    return (self->reactFlags.v & m) != 0;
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

extern "C" {
int BattleUnit_TryAddEffect(BattleUnitView *, int, int, int, int, int, int, int, bool);
void BattleUnit_ApplyHpMpLoss(BattleUnitView *, int, int);
void BattleUnit_PlayHitEffect(BattleUnitView *);
void BattleUnit_StartHitEffect(BattleUnitView *, A);
}

inline bool HasAt(Group *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline bool AnyAt(Group *group, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(group, i, j))
            n++;
    return n > 0;
}

extern "C" int BattleUnit_ApplyHit(BattleUnitView *unit, Res src, bool cmp)
{
    int res = src.action;
    if (cmp) {
        int d = Chara_GetAgility((Actor *)src.src->actor);
        d -= Chara_GetAgility((Actor *)unit->actor);
        if (d >= 0)
            src.dmg = (int)((float)src.dmg * 9.0f * 0.125f);
        src.dmg = (int)((float)src.dmg * 0.5f);
    }
    Args a;
    a.src = src.src;
    a.dst = unit;
    a.slot = src.slot;
    HitEffects_Collect(&a);
    if (a.c2.count > 0) {
        int pow = a.c2.vals[0] + a.c2.vals[1];
        int kind = 9, cmd = 0, who = 1, ex = 0;
        BattleUnit_TryAddEffect(unit, kind, pow, cmd, who, a.c2.turns[0] + a.c2.turns[1], ex, src.src->side, true);
    }
    if (a.c3.count > 0) {
        int pow = a.c3.vals[0] + a.c3.vals[1];
        int kind = 8, cmd = 0, who = 0, ex = 0;
        BattleUnit_TryAddEffect(unit, kind, pow, cmd, who, a.c3.turns[0] + a.c3.turns[1], ex, src.src->side, true);
    }
    if (a.c4.count > 0) {
        if (src.src) {
            Add(src.src, a.c4.turns[0] + a.c4.turns[1]);
        }
    }
    if (a.c5.count > 0) {
        int pow = a.c5.vals[0] + a.c5.vals[1];
        int kind = 0x16, cmd = 0, who = 1, n = 2;
        BattleUnit_TryAddEffect(unit, kind, pow, cmd, who, n, a.c5.turns[0] + a.c5.turns[1], src.src->side, true);
    }
    if (a.c0.count > 0) {
        int n = (int)((float)(src.dmg * (a.c0.turns[0] + a.c0.turns[1])) / 100.0f);
        Chara_AddHp((Actor *)src.src->actor, n);
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery((BattleHud *)b->hud, src.src->side, n, -1, 12, 0, 0, 0);
    }
    int mp = 0;
    if (a.c1.count > 0) {
        int n = (int)((float)(src.dmg * (a.c1.turns[0] + a.c1.turns[1])) / 100.0f);
        Chara_AddMp((Actor *)src.src->actor, n);
        mp = n;
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery((BattleHud *)b->hud, src.src->side, -1, n, 12, 0, 0, 0);
    }
    if (a.c6.count > 0) {
        int pow = a.c6.vals[0] + a.c6.vals[1];
        int kind = 0x11, cmd = 0, who = 0, n = 2;
        BattleUnit_TryAddEffect(unit, kind, pow, cmd, who, n, a.c6.turns[0] + a.c6.turns[1], src.src->side, true);
    }
    Battle *b = Battle_Get();
    if (b) {
        int id = -1;
        if (src.src)
            id = src.src->actionAtk;
        int e1 = AtkData_Get02(id), e2 = AtkData_Get04(id), e3 = AtkData_Get06(id), e4 = AtkData_Get08(id),
            e5 = AtkData_Get0A(id), e6 = AtkData_Get0C(id);
        int k = BattleCmd_GetHitKind((*(Cmds *)&b->side).Get(unit->side, b->actionIdx));
        bool ok = false;
        if (e3 == 1 && k == 2)
            ok = true;
        else if (e3 == 2 && k == 1)
            ok = true;
        else if (e3 == 3 && k == 3)
            ok = true;
        else if (e3 == 0)
            ok = true;
        if (ok && src.src)
            BattleUnit_TryAddEffect(unit, e1, e2, e3, e4, e5, e6, src.src->side, true);
    }
    if (AnyAt(unit->groups, 0x18)) {
        src.dmg = mp = 0;
        if (src.src)
            src.src->hitFlags |= 0x10000;
    }
    int dm = src.dmg;
    if (src.src) {
        src.src->damageTotal += dm;
        src.src->turnDamage += dm;
    }
    BattleUnit_ApplyHpMpLoss(unit, dm, mp);
    if (Chara_GetHp((Actor *)unit->actor) <= 0)
        unit->reactFlags.v = 0;
    else if (src.src) {
        SetF(src.src, 1);
        if (Has(src.src, 2)) {
            ClF(src.src, 2);
        }
        if (Has(src.src, 64)) {
            ClF(src.src, 64);
            SetF(src.src, 2);
        }
        if (b && Battle_GetChain(b) > 0)
            SetF(src.src, 4);
    }
    bool any = AnyAt(unit->groups, 0x16);
    if (res != -1) {
        if (any) {
            res = 8;
            src.action = res;
            BattleUnit_PlayHitEffect(unit);
            if (src.src)
                src.src->hitFlags |= 1;
        } else
            unit->reactFlags.Set(1);
    }
    A m;
    m.sound.u = src.sound;
    m.bone = src.bone;
    m.effect = src.effect;
    BattleUnit_StartHitEffect(unit, m);
    if (res != -1 && unit->reactFlags.Has(2)) {
        m.sound.u = src.sound;
        m.bone = 7;
        m.effect = 0x100700A;
        BattleUnit_StartHitEffect(unit, m);
        unit->reactFlags.Clear(2);
        if (src.src)
            src.src->hitFlags |= 2;
    }
    return res;
}
