#include "game/battle.h"
#include "game/rng.h"

extern "C" {
struct BattleUnitView;
struct Battle;
void Flag_Split(unsigned int, int *, int *);
int Chara_GetKind(Actor *);
void BattleUnit_ClearAilment(BattleUnitView *);
void Battle_RollExtraSkills(Battle *, int);
int rand(void);
void BattleUnit_DeleteEffects(BattleUnitView *, int);
int CharaId_GetBase(int);
void BattleUnit_CreateEffect(BattleUnitView *, int, int, int, int, int);
void Chara_SetHp(void *, int);
}

inline bool HasAt(EffectGroup *g, int j)
{
    int w, k;
    Flag_Split(j, &w, &k);
    return (g->flags[w] & (1 << k)) != 0;
}

struct BattleUnitView : BattleUnit {
    void Clear(int i, int j)
    {
        int w, k;
        Flag_Split(j, &w, &k);
        effects[i].flags[w] &= ~(1 << k);
        effectTurns[i][j] = 0;
        effectAmounts[i][j] = 0;
        effectTypes[i][j] = 0;
        effectIds[i][j] = 0;
    }

    void Wipe(int i)
    {
        for (int n = 0; n < 3; n++)
            effects[i].flags[n] = 0;
    }

    void Set(int i, int j, int a, int b, int c, int d)
    {
        int w, k;
        if (i != 0 && i != 5)
            Wipe(i);
        Flag_Split(j, &w, &k);
        effects[i].flags[w] |= 1 << k;
        effectIds[i][j] = a;
        effectTypes[i][j] = b;
        effectAmounts[i][j] = c;
        effectTurns[i][j] = d;
    }

    void Buff(int bit, int b, int c, int d, int e)
    {
        int keep = ailmentStacks;
        BattleUnit_ClearAilment(this);
        ailmentStacks = keep;
        ailmentFlags |= bit;
        ailmentKind = b;
        ailmentTurns = c;
        ailmentValue = d;
        ailmentSource = e;
    }

    void Part(int i, int b, int c)
    {
        statusMask |= 1 << i;
        statusTypes[i] = b;
        statusValues[i] = c;
    }
};

extern "C" bool BattleUnit_AddEffect(BattleUnit *unit, int op, int a, int slot, int b, int c, int threshold, int e)
{
    if (op <= 0 && op >= 0x3A)
        return false;
    if (!Chara_GetKind(((BattleUnitView *)unit)->actor))
        return false;
    switch (op) {
    case 0x34:
        ((BattleUnitView *)unit)->Buff(0x40, b, c, threshold, e);
        if (((BattleUnitView *)unit)->side == 0) {
            Battle *t = Battle_Get();
            if (t)
                Battle_RollExtraSkills(t, threshold);
        }
        break;
    case 0x1:
        ((BattleUnitView *)unit)->Buff(1, b, c, threshold, e);
        break;
    case 0x2:
        ((BattleUnitView *)unit)->Buff(2, b, c, threshold, e);
        break;
    case 0x2F:
        ((BattleUnitView *)unit)->Buff(32, b, c, threshold, e);
        break;
    case 0x3:
        ((BattleUnitView *)unit)->Buff(4, b, c, threshold, e);
        break;
    case 0x4:
        ((BattleUnitView *)unit)->Buff(8, b, c, threshold, e);
        if (((BattleUnitView *)unit)->side == 0 || ((BattleUnitView *)unit)->side == 1) {
            Battle *t = Battle_Get();
            if (t) {
                int n = ((BattleUnitView *)unit)->side;
                Rng r;
                for (int i = 0; i < 6; i++)
                    t->side[n].paralyzed[i] = r.Next() % 100 <= threshold;
            }
        }
        break;
    case 0x2E:
        ((BattleUnitView *)unit)->Buff(0x10, b, c, threshold, e);
        break;
    case 0x5:
        ((BattleUnitView *)unit)->Part(0, b, c);
        break;
    case 0x6:
        ((BattleUnitView *)unit)->Part(1, b, c);
        break;
    case 0x7:
        ((BattleUnitView *)unit)->Part(2, b, c);
        break;
    case 0x8:
        ((BattleUnitView *)unit)->Part(3, b, c);
        break;
    case 0x9: {
        ((BattleUnitView *)unit)->stunTurns = c;
        BattleUnit_DeleteEffects((BattleUnitView *)unit, 4);
        int k = 0x206A000;
        if (CharaId_GetBase(((BattleUnitView *)unit)->kind) == 0x61)
            k = 0x206A00A;
        BattleUnit_CreateEffect((BattleUnitView *)unit, k, 0, -1, 1, 4);
    } break;
    case 0xA:
        Chara_SetHp(((BattleUnitView *)unit)->actor, 0);
        break;
    case 0xB:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 5))
            ((BattleUnitView *)unit)->Clear(0, 5);
        else
            ((BattleUnitView *)unit)->Set(slot, 0, a, b, c, threshold);
        break;
    case 0xC:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 5))
            ((BattleUnitView *)unit)->Clear(0, 5);
        else
            ((BattleUnitView *)unit)->Set(slot, 1, a, b, c, threshold);
        break;
    case 0xD:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 6))
            ((BattleUnitView *)unit)->Clear(0, 6);
        else
            ((BattleUnitView *)unit)->Set(slot, 2, a, b, c, threshold);
        break;
    case 0xE:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 7))
            ((BattleUnitView *)unit)->Clear(0, 7);
        else
            ((BattleUnitView *)unit)->Set(slot, 3, a, b, c, threshold);
        break;
    case 0xF:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 8))
            ((BattleUnitView *)unit)->Clear(0, 8);
        else
            ((BattleUnitView *)unit)->Set(slot, 4, a, b, c, threshold);
        break;
    case 0x14:
        ((BattleUnitView *)unit)->Set(slot, 9, a, b, c, threshold);
        break;
    case 0x15:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 11))
            ((BattleUnitView *)unit)->Clear(0, 11);
        else
            ((BattleUnitView *)unit)->Set(slot, 10, a, b, c, threshold);
        break;
    case 0x17:
        ((BattleUnitView *)unit)->Set(slot, 12, a, b, c, threshold);
        break;
    case 0x18:
        ((BattleUnitView *)unit)->Set(slot, 13, a, b, c, threshold);
        break;
    case 0x19:
        ((BattleUnitView *)unit)->Set(slot, 14, a, b, c, threshold);
        break;
    case 0x1A:
        ((BattleUnitView *)unit)->Set(slot, 15, a, b, c, threshold);
        break;
    case 0x1B:
        ((BattleUnitView *)unit)->Set(slot, 16, a, b, c, threshold);
        break;
    case 0x27:
        ((BattleUnitView *)unit)->Set(slot, 17, a, b, c, threshold);
        break;
    case 0x1C:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 5))
            ((BattleUnitView *)unit)->Clear(0, 5);
        else
            ((BattleUnitView *)unit)->Set(slot, 0, a, b, c, threshold);
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 6))
            ((BattleUnitView *)unit)->Clear(0, 6);
        else
            ((BattleUnitView *)unit)->Set(slot, 2, a, b, c, threshold);
        ((BattleUnitView *)unit)->Set(slot, 20, a, b, c, threshold);
        break;
    case 0x1D:
        ((BattleUnitView *)unit)->Set(slot, 19, a, b, c, threshold);
        break;
    case 0x1E:
        ((BattleUnitView *)unit)->Set(slot, 20, a, b, c, threshold);
        break;
    case 0x1F:
        ((BattleUnitView *)unit)->Set(slot, 21, a, b, c, threshold);
        break;
    case 0x20:
        ((BattleUnitView *)unit)->Set(slot, 22, a, b, c, threshold);
        break;
    case 0x21:
        ((BattleUnitView *)unit)->Set(slot, 23, a, b, c, threshold);
        break;
    case 0x22:
        ((BattleUnitView *)unit)->Set(slot, 24, a, b, c, threshold);
        break;
    case 0x23:
        ((BattleUnitView *)unit)->Set(slot, 25, a, b, c, threshold);
        break;
    case 0x24:
        ((BattleUnitView *)unit)->Set(slot, 26, a, b, c, threshold);
        break;
    case 0x25:
        ((BattleUnitView *)unit)->Set(slot, 27, a, b, c, threshold);
        break;
    case 0x26:
        ((BattleUnitView *)unit)->Set(slot, 28, a, b, c, threshold);
        break;
    case 0x31:
        ((BattleUnitView *)unit)->Set(slot, 30, a, b, c, threshold);
        break;
    case 0x33:
        ((BattleUnitView *)unit)->Set(slot, 31, a, b, c, threshold);
        break;
    case 0x35:
        ((BattleUnitView *)unit)->Set(slot, 32, a, b, c, threshold);
        break;
    case 0x38:
        ((BattleUnitView *)unit)->Set(slot, 33, a, b, c, threshold);
        break;
    case 0x32:
        ((BattleUnitView *)unit)->Set(slot, 34, a, b, c, threshold);
        break;
    case 0x10:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 0))
            ((BattleUnitView *)unit)->Clear(0, 0);
        else if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 1))
            ((BattleUnitView *)unit)->Clear(0, 1);
        else
            ((BattleUnitView *)unit)->Set(slot, 5, a, b, c, threshold);
        break;
    case 0x11:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 2))
            ((BattleUnitView *)unit)->Clear(0, 2);
        else
            ((BattleUnitView *)unit)->Set(slot, 6, a, b, c, threshold);
        break;
    case 0x12:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 3))
            ((BattleUnitView *)unit)->Clear(0, 3);
        else
            ((BattleUnitView *)unit)->Set(slot, 7, a, b, c, threshold);
        break;
    case 0x13:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 4))
            ((BattleUnitView *)unit)->Clear(0, 4);
        else
            ((BattleUnitView *)unit)->Set(slot, 8, a, b, c, threshold);
        break;
    case 0x16:
        if (slot == 0 && HasAt(((BattleUnitView *)unit)->effects, 10))
            ((BattleUnitView *)unit)->Clear(0, 10);
        else
            ((BattleUnitView *)unit)->Set(slot, 11, a, b, c, threshold);
        break;
    }
    return true;
}
