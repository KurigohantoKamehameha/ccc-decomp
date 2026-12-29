#include "game/battle.h"
#include "game/battle_unit_funcs.h"
#include "game/flag_funcs.h"
#include "game/battle_unit_globals.h"

struct BattleUnitView : BattleUnit {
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

inline bool HasAt(EffectGroup *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline int Get(int (*t)[35], int i, int j)
{
    return t[i][j];
}

extern "C" {
extern const int g_StolenBuffEffects[21];

bool BattleUnit_StealBuffs(BattleUnitView *unit, void *arg)
{
    bool r = false;
    for (unsigned int k = 0; k < 21; k++) {
        for (int i = 0; i < 7; i++) {
            if (HasAt(unit->effects, i, g_BuffEffects[k])) {
                r = true;
                BattleUnit_AddEffect((BattleUnit *)arg, g_StolenBuffEffects[k],
                    Get(unit->effectIds, i, g_BuffEffects[k]), i, Get(unit->effectTypes, i, g_BuffEffects[k]),
                    Get(unit->effectAmounts, i, g_BuffEffects[k]), Get(unit->effectTurns, i, g_BuffEffects[k]), 0);
                unit->Clear(i, g_BuffEffects[k]);
            }
        }
    }
    return r;
}
}
