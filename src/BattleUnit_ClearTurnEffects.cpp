#include "game/battle_skills.h"

struct Bits {
    unsigned v;

    void Clear(int i) { v &= ~(1u << i); }

    void Clear2(int i)
    {
        unsigned b = 1u << i;
        v &= ~b;
    }
};

struct Unit {
    char pad[0x140];
    int active, type;
    char gap[0x10];

    union {
        unsigned mask;
        Bits bits;
    };

    int kinds[4], values[4];
    int pending;
    Effects effects;
    int ids[7][35], types[7][35], amounts[7][35], times[7][35];
};

extern "C" void BattleUnit_ClearAilment(Unit *);
extern "C" void BattleUnit_DeleteEffects(Unit *, int);

static inline int AnyEffects(Unit *unit)
{
    for (int i = 0; i < 7; ++i)
        for (int j = 0; j < 3; ++j)
            if (unit->effects.groups[i].flags[j])
                return 1;
    return 0;
}

extern "C" void BattleUnit_ClearTurnEffects(Unit *unit, int arg1, int arg2, int arg3)
{
    if (unit->active && (unit->type == 1 || unit->type == 2)) {
        BattleUnit_ClearAilment(unit);
    }
    if (unit->mask) {
        int i = 0;
        for (; i < 4; ++i) {
            if (unit->kinds[i] == 1 || unit->kinds[i] == 2) {
                unit->bits.Clear(i);
                unit->values[i] = 0;
                unit->kinds[i] = 0;
            }
        }
    }
    unit->pending = 0;
    BattleUnit_DeleteEffects(unit, 4);
    if (AnyEffects(unit)) {
        int i = 0;
        while (i < 7) {
            for (int j = 0; j < 35; ++j) {
                if (unit->types[i][j] == 1 || unit->types[i][j] == 2) {
                    int word, bit;
                    Flag_Split(j, &word, &bit);
                    unit->effects.groups[i].flags[word] &= ~(1u << bit);
                    unit->times[i][j] = 0;
                    unit->amounts[i][j] = 0;
                    unit->types[i][j] = 0;
                    unit->ids[i][j] = 0;
                }
            }
            ++i;
        }
    }
}
