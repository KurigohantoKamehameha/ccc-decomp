#include "game/battle.h"
#include "game/rng.h"

extern "C" {
void Flag_Split(unsigned, int *, int *);
}
struct Chara;

struct BattleUnitView : BattleUnit {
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

inline bool HasAt(EffectGroup *g, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (g[i].flags[word] & (1 << bit)) != 0;
}

extern "C" const int g_BuffEffects[21];

inline bool AnyAt(EffectGroup *g, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(g, i, j))
            n++;
    return n > 0;
}

extern "C" bool BattleUnit_RemoveBuffs(BattleUnitView *unit, int mode)
{
    bool r = false;
    if (mode == 1) {
        int ids[21];
        int n = 0;
        for (unsigned int k = 0; k < 21; k++)
            if (AnyAt(unit->effects, g_BuffEffects[k]))
                ids[n++] = g_BuffEffects[k];
        if (n > 0) {
            Rng g;
            int x = g.Next() % n;
            for (int i = 0; i < 7; i++) {
                if (HasAt(unit->effects, i, ids[x]))
                    r = true;
                unit->Clear(i, ids[x]);
            }
        }
    } else if (mode == 2) {
        for (unsigned int k = 0; k < 21; k++)
            for (int i = 0; i < 7; i++) {
                if (HasAt(unit->effects, i, g_BuffEffects[k]))
                    r = true;
                unit->Clear(i, g_BuffEffects[k]);
            }
    }
    return r;
}
