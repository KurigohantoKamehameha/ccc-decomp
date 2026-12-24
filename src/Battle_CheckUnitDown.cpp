#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {
void Flag_Split(unsigned, int *, int *);
}

struct BattleUnitView : BattleUnit {
    void Clear(int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[0].flags[word] &= ~(1 << bit);
        effectTurns[0][j] = 0;
        effectAmounts[0][j] = 0;
        effectTypes[0][j] = 0;
        effectIds[0][j] = 0;
    }

    int Value(int j)
    {
        int *v = effectTurns[0];
        return v[j];
    }
};

static inline bool HasFlag(EffectGroup *group, int word, int bit)
{
    return (group->flags[word] & (1u << bit)) != 0;
}

static inline bool HasEffect(BattleUnitView *u, unsigned flag)
{
    int count = 0;
    int i = 0;
    int word, bit;
    int *wordOut = &word;
    int *bitOut = &bit;
    EffectGroup *group = u->effects;
    for (; i < 7; ++i, ++group) {
        Flag_Split(flag, wordOut, bitOut);
        if (HasFlag(group, word, bit))
            ++count;
    }
    return count > 0;
}

extern "C" {
int BattleUnit_IsDead(BattleUnitView *);
void BattleUnit_StartAction(BattleUnitView *, int);

inline BattleUnitView *At(BattleUnitView **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline unsigned char Locked(Battle *b, int i)
{
    int r = 0;
    if ((i == 1 && (g_Battle->flags & 0x400)) || b->undying[i])
        r = 1;
    return r;
}

int Battle_CheckUnitDown(Battle *battle, int i, unsigned char quick)
{
    bool r = 0;
    int pad[2];
    int *w = pad;
    BattleUnitView *u = At((BattleUnitView **)battle->units, i);
    int locked = Locked(battle, i);
    if (BattleUnit_IsDead(u) && !locked) {
        if (quick)
            r = 1;
        else if (u->state != 6 && HasEffect(u, 0x14)) {
            battle->revived[i] = 1;
            int n = u->Value(0x14);
            battle->reviveHpPercent[i] = n < 1 ? 1 : n;
            u->Clear(0x14);
        } else {
            if (u->state != 6)
                BattleUnit_StartAction(u, 6);
            r = 1;
        }
    }
    return r;
}
}
