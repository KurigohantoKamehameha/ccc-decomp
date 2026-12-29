#include "game/battle.h"
#include "game/rng.h"
#include "game/battle_unit_funcs.h"
#include "game/flag_funcs.h"
#include "game/battle_unit_globals.h"

struct Chara;

inline bool HasAt(EffectGroup *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

inline bool AnyAt(EffectGroup *group, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(group, i, j))
            n++;
    return n > 0;
}

bool BattleUnit_RemoveBuffs(BattleUnit *unit, int mode)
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
                unit->ClearEffect(i, ids[x]);
            }
        }
    } else if (mode == 2) {
        for (unsigned int k = 0; k < 21; k++)
            for (int i = 0; i < 7; i++) {
                if (HasAt(unit->effects, i, g_BuffEffects[k]))
                    r = true;
                unit->ClearEffect(i, g_BuffEffects[k]);
            }
    }
    return r;
}
