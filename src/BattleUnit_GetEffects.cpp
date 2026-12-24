#include "game/battle.h"

extern "C" void Flag_Split(unsigned, int *, int *);

struct Group {
    unsigned int flags[3];
};

struct BattleUnitView : BattleUnit {
    int Turn(int g, int j)
    {
        int *v = effectTurns[0];
        return v[g * 35 + j];
    }

    int Val(int g, int j)
    {
        int *v = effectIds[0];
        return v[g * 35 + j];
    }
};

inline bool Has(Group *g, int i, int id)
{
    int word, bit;
    Flag_Split(id, &word, &bit);
    return (g[i].flags[word] & (1 << bit)) != 0;
}

extern "C" int BattleUnit_GetEffects(BattleUnitView *unit, int *turns, int *vals, int mode, int id)
{
    int n = 0;
    for (int i = 0; i < 2; i++) {
        vals[i] = 0;
        turns[i] = 0;
    }
    if (Has(((Group *)unit->effects), 0, id)) {
        turns[0] = unit->Turn(0, id);
        vals[0] = unit->Val(0, id);
        n = 1;
    }
    if ((mode == 1 || mode == -1) && Has(((Group *)unit->effects), 2, id)) {
        turns[n] = unit->Turn(2, id);
        vals[n] = unit->Val(2, id);
        n++;
    }
    if ((mode == 2 || mode == -1) && Has(((Group *)unit->effects), 1, id)) {
        turns[n] = unit->Turn(1, id);
        vals[n] = unit->Val(1, id);
        n++;
    }
    if ((mode == 3 || mode == -1) && Has(((Group *)unit->effects), 3, id)) {
        turns[n] = unit->Turn(3, id);
        vals[n] = unit->Val(3, id);
        n++;
    }
    return n;
}
