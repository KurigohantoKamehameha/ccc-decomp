#include "game/battle.h"

extern "C" {
void BattleUnit_ClearAilment(void *);
void BattleUnit_DeleteEffects(void *, int);
void Flag_Split(unsigned int, int *, int *);
}

struct BattleUnitView : BattleUnit {
    int St(int i) const
    {
        const int *p = statusTypes;
        return p[i];
    }

    unsigned int Any() const { return statusMask; }

    bool Has4(int i) const { return (statusMask & (1 << i)) != 0; }

    void Clear4(int i)
    {
        statusMask &= ~(1 << i);
        statusValues[i] = 0;
        statusTypes[i] = 0;
    }

    void Clear(int j, int k)
    {
        int q, r;
        Flag_Split(k, &q, &r);
        effects[j].flags[q] &= ~(1 << r);
        effectTurns[j][k] = 0;
        effectAmounts[j][k] = 0;
        effectTypes[j][k] = 0;
        effectIds[j][k] = 0;
    }
};

inline bool Get(const EffectGroup *f, int q, int r)
{
    return (f->flags[q] & (1 << r)) != 0;
}

inline int GetI(const int *p, int k)
{
    return p[k];
}

inline bool K1(const BattleUnitView *u, int n, int k)
{
    int q, r;
    Flag_Split(k, &q, &r);
    return Get(&u->effects[n], q, r);
}

inline int T1(const BattleUnitView *u, int n, int k)
{
    return GetI(u->effectTypes[n], k);
}

extern "C" bool BattleUnit_CureAilments(BattleUnitView *unit, int kind)
{
    bool r = false;
    int i, j;
    if (kind != 0 || !(unit->ailmentFlags & 1)) {
        r = unit->ailmentFlags != 0;
        BattleUnit_ClearAilment(unit);
    }
    if (kind == 1 || kind == 2) {
        if (!r && unit->stunTurns > 0)
            r = true;
        unit->stunTurns = 0;
        BattleUnit_DeleteEffects(unit, 4);
        if (kind == 1) {
            for (int i = 0, *st = unit->statusTypes; i < 4; i++) {
                if (unit->Has4(i) && st[i] != 3) {
                    if (!r && unit->Any())
                        r = true;
                    unit->Clear4(i);
                }
            }
            for (j = 0; j < 7; j++) {
                if (!K1(unit, j, 5) || T1(unit, j, 5) != 3) {
                    if (!r && K1(unit, j, 5))
                        r = true;
                    unit->Clear(j, 5);
                }
                if (!K1(unit, j, 6) || T1(unit, j, 6) != 3) {
                    if (!r && K1(unit, j, 6))
                        r = true;
                    unit->Clear(j, 6);
                }
                if (!K1(unit, j, 7) || T1(unit, j, 7) != 3) {
                    if (!r && K1(unit, j, 7))
                        r = true;
                    unit->Clear(j, 7);
                }
                if (!K1(unit, j, 8) || T1(unit, j, 8) != 3) {
                    if (!r && K1(unit, j, 8))
                        r = true;
                    unit->Clear(j, 8);
                }
                if (!K1(unit, j, 11) || T1(unit, j, 11) != 3) {
                    if (!r && K1(unit, j, 11))
                        r = true;
                    unit->Clear(j, 11);
                }
                if (!K1(unit, j, 25) || T1(unit, j, 25) != 3) {
                    if (!r && K1(unit, j, 25))
                        r = true;
                    unit->Clear(j, 25);
                }
                if (!K1(unit, j, 28) || T1(unit, j, 28) != 3) {
                    if (!r && K1(unit, j, 28))
                        r = true;
                    unit->Clear(j, 28);
                }
            }
        } else if (kind == 2) {
            if (!r && unit->statusMask != 0)
                r = true;
            unit->statusMask = 0;
            for (i = 0; i < 4; i++) {
                unit->statusValues[i] = 0;
                unit->statusTypes[i] = 0;
            }
            for (j = 0; j < 7; j++) {
                if (!r && K1(unit, j, 5))
                    r = true;
                unit->Clear(j, 5);
                if (!r && K1(unit, j, 6))
                    r = true;
                unit->Clear(j, 6);
                if (!r && K1(unit, j, 7))
                    r = true;
                unit->Clear(j, 7);
                if (!r && K1(unit, j, 8))
                    r = true;
                unit->Clear(j, 8);
                if (!r && K1(unit, j, 11))
                    r = true;
                unit->Clear(j, 11);
                if (!r && K1(unit, j, 25))
                    r = true;
                unit->Clear(j, 25);
                if (!r && K1(unit, j, 28))
                    r = true;
                unit->Clear(j, 28);
                if (!r && K1(unit, j, 5))
                    r = true;
            }
        }
    }
    return r;
}
