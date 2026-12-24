#include "game/vec_copy.h"

struct Group {
    unsigned int flags[3];
};
struct Unit;

struct Res {
    int dmg, action;
    Unit *src;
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
    Unit *src, *dst;
    int slot;
    Contrib c0, c1, c2, c3, c4, c5, c6;
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

struct Unit {
    void *actor;
    Unit *foe;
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

    void Add(int n)
    {
        if (chargeLevel < 10) {
            chargeLevel += n;
            chargeLevel = Clamp(chargeLevel, 0, 6);
        }
    }

    bool Has(unsigned int m) const { return (condFlags.v & m) != 0; }

    int N1144() const { return chargeLevel; }

    void SetF(int m) { condFlags.v |= m; }

    void ClF(int m) { condFlags.v &= ~m; }

    void Drop(int m)
    {
        if (Has(m))
            ClF(m);
    }

    void Mv(int k)
    {
        if (k == 1) {
            SetF(1);
            if (Has(2))
                ClF(2);
        } else {
            if (Has(0x40))
                ClF(0x40);
            SetF(2);
        }
    }

    void Mw(int k)
    {
        SetF(k);
        switch (k) {
        case 1:
            if (Has(2))
                ClF(2);
            break;
        case 2:
            break;
        }
    }

    void Dr2(int m)
    {
        if (!Has(m))
            return;
        ClF(m);
    }

    bool Hq(unsigned int m) const
    {
        if (condFlags.v & m)
            return true;
        return false;
    }

    void Dr3(int m)
    {
        if (Has(m)) {
            ClF(m);
            return;
        }
    }

    void St(int m, bool on)
    {
        if (on)
            SetF(m);
        else
            ClF(m);
    }

    void Sx(int m)
    {
        if (m)
            SetF(m);
    }

    void Sy(int m)
    {
        if (m == 0)
            return;
        SetF(m);
    }

    bool HasC(unsigned int m) const { return (reactFlags.v & m) != 0; }
};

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

struct Battle {
    char p[0xF4];
    Unit *u[4];
    Cmds cmds;
    char q[8];
    int actionIdx;
    char r[0xB8];
    void *hud;
};

extern "C" {
void Flag_Split(unsigned, int *, int *);
int Chara_GetAgility(void *);
void HitEffects_Collect(Args *);
int BattleUnit_TryAddEffect(Unit *, int, int, int, int, int, int, int, bool);
void Chara_AddHp(void *, int);
void Chara_AddMp(void *, int);
Battle *Battle_Get(void);
void BattleHud_ShowRecovery(void *, int, int, int, int, int, int, int);
short AtkData_Get02(int);
short AtkData_Get04(int);
short AtkData_Get06(int);
short AtkData_Get08(int);
short AtkData_Get0A(int);
short AtkData_Get0C(int);
int BattleCmd_GetHitKind(int);
void BattleUnit_ApplyHpMpLoss(Unit *, int, int);
int Chara_GetHp(void *);
int Battle_GetChain(Battle *);
void BattleUnit_PlayHitEffect(Unit *);
void BattleUnit_StartHitEffect(Unit *, A);
}

inline bool HasAt(Group *g, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (g[i].flags[word] & (1 << bit)) != 0;
}

inline bool AnyAt(Group *g, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(g, i, j))
            n++;
    return n > 0;
}

extern "C" int BattleUnit_ApplyHit(Unit *unit, Res src, bool cmp)
{
    int res = src.action;
    if (cmp) {
        int d = Chara_GetAgility(src.src->actor);
        d -= Chara_GetAgility(unit->actor);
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
            src.src->Add(a.c4.turns[0] + a.c4.turns[1]);
        }
    }
    if (a.c5.count > 0) {
        int pow = a.c5.vals[0] + a.c5.vals[1];
        int kind = 0x16, cmd = 0, who = 1, n = 2;
        BattleUnit_TryAddEffect(unit, kind, pow, cmd, who, n, a.c5.turns[0] + a.c5.turns[1], src.src->side, true);
    }
    if (a.c0.count > 0) {
        int n = (int)((float)(src.dmg * (a.c0.turns[0] + a.c0.turns[1])) / 100.0f);
        Chara_AddHp(src.src->actor, n);
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery(b->hud, src.src->side, n, -1, 12, 0, 0, 0);
    }
    int mp = 0;
    if (a.c1.count > 0) {
        int n = (int)((float)(src.dmg * (a.c1.turns[0] + a.c1.turns[1])) / 100.0f);
        Chara_AddMp(src.src->actor, n);
        mp = n;
        Battle *b = Battle_Get();
        if (b)
            BattleHud_ShowRecovery(b->hud, src.src->side, -1, n, 12, 0, 0, 0);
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
        int k = BattleCmd_GetHitKind(b->cmds.Get(unit->side, b->actionIdx));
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
    if (Chara_GetHp(unit->actor) <= 0)
        unit->reactFlags.v = 0;
    else if (src.src) {
        src.src->SetF(1);
        if (src.src->Has(2)) {
            src.src->ClF(2);
        }
        if (src.src->Has(64)) {
            src.src->ClF(64);
            src.src->SetF(2);
        }
        if (b && Battle_GetChain(b) > 0)
            src.src->SetF(4);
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
