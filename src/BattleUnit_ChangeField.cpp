#include "game/battle.h"
#include "game/battle_unit.h"
extern "C" {
void Flag_Split(unsigned, int *, int *);
}
struct Chara;

struct BattleUnitView : BattleUnit {
    int K() const { return kind; }

    bool Has(int i, int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        EffectGroup *g = effects;
        return (g[i].flags[word] & (1 << bit)) != 0;
    }

    bool Any() const
    {
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 3; j++)
                if (effects[i].flags[j])
                    return true;
        return false;
    }

    void Clear(int i, int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[i].flags[word] &= ~(1 << bit);
        effectTurns[i][j] = 0;
        effectAmounts[i][j] = 0;
        effectTypes[i][j] = 0;
        effectIds[i][j] = 0;
    }
};

extern "C" {
bool BattleUnit_CheckCond(BattleUnitView *, int);
int BattleEffect_GetBaseFieldSlot(void);
int BattleEffect_GetFieldSlot(void);
void BattleEffect_SetFieldSlot(int);
void *BattleEffect_GetField(int);
void FieldMap_RestoreBloom(void *);
void Battle_BindFieldTint(Battle *);
void BattleEffect_SetBaseFieldSlot(int);
}

extern "C" int BattleUnit_ChangeField(BattleUnit *unit, int a, int b)
{
    if (BattleUnit_CheckCond((BattleUnitView *)unit, b)) {
        Battle *bt = Battle_Get();
        if (bt) {
            int cur = BattleEffect_GetBaseFieldSlot();
            int k = a;
            if (a == -1)
                k = cur;
            int kk = k;
            int old = BattleEffect_GetFieldSlot();
            BattleEffect_SetFieldSlot(kk);
            if (BattleEffect_GetFieldSlot() != 3) {
                if ((k == 1 || k == 2) && a != -1) {
                    int v = 3;
                    if (((BattleUnitView *)unit)->kind == 0x13 || ((BattleUnitView *)unit)->kind == 0x2D)
                        v = 1;
                    bt->houguFieldTurns = v;
                    if (((BattleUnitView *)unit)->kind == 0x12 || ((BattleUnitView *)unit)->kind == 0x21) {
                        ((BattleUnitView *)unit)->chargeLevel = 10;
                        if (((BattleUnitView *)unit)->K() == 0x21 && ((BattleUnitView *)unit)->side == 1) {
                            Battle *q = Battle_Get();
                            if (q)
                                q->timeFlags |= 8;
                        }
                    }
                    if (((BattleUnitView *)unit)->Has(0, 0x19))
                        ((BattleUnitView *)unit)->Clear(0, 0x19);
                    if (((BattleUnitView *)unit)->foe) {
                        if (((BattleUnitView *)unit)->foe->chargeLevel >= 10) {
                            ((BattleUnitView *)unit)->foe->chargeLevel = 0;
                            if (((BattleUnitView *)unit)->side == 0) {
                                Battle *q = Battle_Get();
                                if (q)
                                    q->timeFlags |= 0x10;
                            }
                        }
                        if (((BattleUnitView *)((BattleUnitView *)unit)->foe)->Has(0, 0x1B))
                            ((BattleUnitView *)((BattleUnitView *)unit)->foe)->Clear(0, 0x1B);
                    }
                }
                void *p = BattleEffect_GetField(kk);
                if (p)
                    FieldMap_RestoreBloom(p);
                Battle_BindFieldTint(bt);
                if (a != -1) {
                    if (((BattleUnitView *)unit)->side == 0 && k == 1)
                        BattleEffect_SetBaseFieldSlot(0);
                    else if (((BattleUnitView *)unit)->side == 1 && k == 2)
                        BattleEffect_SetBaseFieldSlot(0);
                }
            } else
                BattleEffect_SetBaseFieldSlot(old);
        }
    }
    return 0;
}
