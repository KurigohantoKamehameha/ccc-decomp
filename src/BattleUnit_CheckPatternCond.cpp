#include "game/battle.h"

extern "C" void Flag_Split(unsigned int, int *, int *);

struct Flags {
    unsigned int w[3];

    bool Has(int k) const
    {
        int q, r;
        Flag_Split(k, &q, &r);
        return (w[q] & (1 << r)) != 0;
    }
};

struct BattleUnitView : BattleUnit {
    const Flags *Fl(int i) const
    {
        const Flags *p = ((Flags *)effects);
        return &p[i];
    }

    bool HasF(int n, int k) const;
    bool AnyF(int k) const;
    int CntA() const;
    int CntB() const;
    int CntC() const;
    void Add(int i, int &c) const;
    bool AnyG(int k) const;
};

struct BattleSideView : BattleSide {
    int Id(int i) const
    {
        const int *p = lastCmds;
        return p[i];
    }

    unsigned char On(unsigned int i) const { return prevSkillUsed[i]; }
};

struct BattleView : Battle {
    const BattleSideView &At(int i) const
    {
        const BattleSideView *p = ((BattleSideView *)side);
        return p[i];
    }

    bool Is(int m) const { return (flags & m) != 0; }
};

extern "C" {
float Chara_GetHpPercent(Actor *);
float Chara_GetMpPercent(Actor *);
void Flag_Split(unsigned int, int *, int *);
bool BattleUnit_HasEffectOp(BattleUnitView *, int);
int UnitPattern_GetPriority(int);
}

inline bool HasA(const Flags *f, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return (f[n].w[q] & (1 << r)) != 0;
}

inline bool Has(const Flags *f, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return (f->w[q] & (1 << r)) != 0;
}

inline bool BattleUnitView::HasF(int n, int k) const
{
    const Flags *f = ((Flags *)effects);
    int q, r;
    Flag_Split(k, &q, &r);
    return (f[n].w[q] & (1 << r)) != 0;
}

inline bool BattleUnitView::AnyF(int i) const
{
    for (int k = 0; k < 7; k++) {
        if (Has(&((Flags *)effects)[k], i))
            return true;
    }
    return false;
}

inline bool BattleUnitView::AnyG(int i) const
{
    const Flags *p = ((Flags *)effects);
    for (int k = 0; k < 7; k++) {
        if (Has(p + k, i))
            return true;
    }
    return false;
}

inline bool Get(const Flags *f, int q, int r)
{
    return (f->w[q] & (1 << r)) != 0;
}

inline const Flags *At(const Flags *f, int n)
{
    return f + n;
}

inline bool K1(const BattleUnitView *u, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&((Flags *)u->effects)[n], q, r);
}

inline int BattleUnitView::CntA() const
{
    int c = 0;
    for (int i = 0; i < 35; i++) {
        for (int k = 0; k < 7; k++) {
            if (K1(this, k, i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

inline int BattleUnitView::CntB() const
{
    int c = 0;
    for (int i = 0; i < 35; i++) {
        const Flags *p = ((Flags *)effects);
        for (int k = 0; k < 7; k++, p++) {
            if (Has(p, i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

inline int BattleUnitView::CntC() const
{
    const Flags *f = ((Flags *)effects);
    int c = 0;
    for (int i = 0; i < 35; i++) {
        for (int k = 0; k < 7; k++) {
            if (Has(&f[k], i)) {
                c++;
                break;
            }
        }
    }
    return c;
}

inline void BattleUnitView::Add(int i, int &c) const
{
    for (int k = 0; k < 7; k++) {
        if (Has(&((Flags *)effects)[k], i)) {
            c++;
            break;
        }
    }
}

extern "C" bool BattleUnit_CheckPatternCond(BattleUnitView *unit, int type, int kind)
{
    BattleView *b = ((BattleView *)Battle_Get());
    if (b == 0)
        return 0;
    bool r = false;
    Actor *o0 = unit->master ? unit->master->actor : 0;
    BattleUnitView *t = (BattleUnitView *)unit->foe;
    Actor *o = o0;
    Actor *ta = t ? t->actor : 0;
    switch (type) {
    case 0x0:
        r = true;
        break;
    case 0x1:
        r = Chara_GetHpPercent(unit->actor) <= 25.0f;
        break;
    case 0x2:
        r = Chara_GetHpPercent(unit->actor) <= 50.0f;
        break;
    case 0x3:
        r = Chara_GetHpPercent(unit->actor) >= 51.0f;
        break;
    case 0x4:
        r = Chara_GetMpPercent(unit->actor) == 100.0f;
        break;
    case 0x5:
        r = Chara_GetMpPercent(unit->actor) >= 75.0f;
        break;
    case 0x6:
        r = Chara_GetMpPercent(unit->actor) >= 50.0f;
        break;
    case 0x7:
        r = Chara_GetMpPercent(unit->actor) >= 25.0f;
        break;
    case 0x8:
        r = o && Chara_GetMpPercent(o) == 100.0f;
        break;
    case 0x9:
        r = o && Chara_GetMpPercent(o) >= 75.0f;
        break;
    case 0xa:
        r = o && Chara_GetMpPercent(o) >= 50.0f;
        break;
    case 0xb:
        r = o && Chara_GetMpPercent(o) >= 25.0f;
        break;
    case 0xc:
        r = unit->ailmentFlags != 0;
        break;
    case 0xd:
        r = t->ailmentFlags != 0;
        break;
    case 0xe:
        r = b->actionCount >= 0x48;
        break;
    case 0xf:
        r = b->actionCount >= 0x24;
        break;
    case 0x10:
        r = b->actionCount >= 0x12;
        break;
    case 0x11:
        r = b->actionCount < 0x12;
        break;
    case 0x19:
        r = !b->Is(8);
        break;
    case 0x1a:
        r = b->Is(8);
        break;
    case 0x1b:
        r = b->turn + 1 == kind;
        break;
    case 0x1c:
        r = (b->turn + 1) % kind == 0;
        break;
    case 0x1d:
        r = (b->turn + 1) % kind == 1;
        break;
    case 0x1e:
        r = (b->turn + 1) % kind == 2;
        break;
    case 0x1f:
        r = (b->turn + 1) % kind == 3;
        break;
    case 0x20:
        r = (b->turn + 1) % kind == 4;
        break;
    case 0x21:
        r = (b->turn + 1) % kind == 5;
        break;
    case 0x34:
        r = (b->turn + 1) % kind == 6;
        break;
    case 0x35:
        r = (b->turn + 1) % kind == 7;
        break;
    case 0x36:
        r = (b->turn + 1) % kind == 8;
        break;
    case 0x37:
        r = (b->turn + 1) % kind == 9;
        break;
    case 0x22:
        r = b->turn + 1 >= kind;
        break;
    case 0x23:
        r = Chara_GetHpPercent(unit->actor) <= (float)kind;
        break;
    case 0x24:
        r = Chara_GetHpPercent(unit->actor) > (float)kind;
        break;
    case 0x25:
        if (kind >= 0 && kind < 7) {
            int c = 0;
            for (int i = 0; i < 35; i++) {
                if (HasA(((Flags *)unit->effects), kind, i))
                    c++;
            }
            r = c > 0;
        }
        break;
    case 0x26:
        if (kind >= 0 && kind < 7) {
            int c = 0;
            for (int i = 0; i < 35; i++) {
                if (HasA(((Flags *)unit->effects), kind, i))
                    c++;
            }
            r = c < 1;
        }
        break;
    case 0x27:
        r = BattleUnit_HasEffectOp(unit, kind);
        break;
    case 0x28:
        r = !BattleUnit_HasEffectOp(unit, kind);
        break;
    case 0x29: {
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (b->At(unit->side).Id(i) == id && b->At(unit->side).On(i)) {
                r = true;
                break;
            }
        }
    } break;
    case 0x2a: {
        r = true;
        int id = UnitPattern_GetPriority(kind);
        for (int i = 0; i < 6; i++) {
            if (b->At(unit->side).Id(i) == id && b->At(unit->side).On(i)) {
                r = false;
                break;
            }
        }
    } break;
    case 0x2b:
        r = unit->houguUses == 0;
        break;
    case 0x2c:
        r = Chara_GetHpPercent(ta) <= (float)kind;
        break;
    case 0x2d:
        r = Chara_GetHpPercent(ta) > (float)kind;
        break;
    case 0x2e: {
        int c = t->CntA();
        r = c >= kind;
    } break;
    case 0x2f:
        r = BattleUnit_HasEffectOp(t, kind);
        break;
    case 0x30:
        switch (kind) {
        case 1:
            r = BattleUnit_HasEffectOp(t, 5);
            break;
        case 2:
            r = BattleUnit_HasEffectOp(t, 6);
            break;
        case 3:
            r = BattleUnit_HasEffectOp(t, 7);
            break;
        case 4:
            r = BattleUnit_HasEffectOp(t, 8);
            break;
        }
        break;
    case 0x31:
        switch (kind) {
        case 1:
            r = !BattleUnit_HasEffectOp(t, 5);
            break;
        case 2:
            r = !BattleUnit_HasEffectOp(t, 6);
            break;
        case 3:
            r = !BattleUnit_HasEffectOp(t, 7);
            break;
        case 4:
            r = !BattleUnit_HasEffectOp(t, 8);
            break;
        }
        break;
    case 0x3b:
    case 0x3c:
    case 0x3d: {
        unsigned int c = 0;
        if (BattleUnit_HasEffectOp(t, 5))
            c = 1;
        if (BattleUnit_HasEffectOp(t, 6))
            c++;
        if (BattleUnit_HasEffectOp(t, 7))
            c++;
        if (BattleUnit_HasEffectOp(t, 8))
            c++;
        if (type == 0x3b)
            r = (int)c >= kind;
        else if (type == 0x3c)
            r = (int)c <= kind;
        else if (type == 0x3d)
            r = kind == c;
        break;
    }
    case 0x32:
        for (int i = 0; i < 6; i++) {
            if (b->At(t->side).Id(i) == 0x20) {
                r = true;
                break;
            }
        }
        break;
    case 0x33:
        r = BattleUnit_HasEffectOp(t, 5) && BattleUnit_HasEffectOp(t, 6) && BattleUnit_HasEffectOp(t, 7) &&
            BattleUnit_HasEffectOp(t, 8);
        break;
    case 0x38:
        r = unit->houguUses >= kind;
        break;
    case 0x39:
        r = unit->houguUses <= kind;
        break;
    case 0x3a:
        r = unit->houguUses == kind;
        break;
    case 0x3e:
        r = unit->chargeLevel <= kind;
        break;
    case 0x3f:
        r = unit->chargeLevel > kind;
        break;
    default:
        r = false;
        break;
    }
    return r;
}
