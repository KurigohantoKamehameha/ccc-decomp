#ifndef GAME_ACTOR_CONTRIBUTIONS_H
#define GAME_ACTOR_CONTRIBUTIONS_H

typedef struct BattleUnit BattleUnit;

typedef struct Contributions {
    int count;
    int values[2];
    int sources[2];
} Contributions;

extern int BattleUnit_GetEffects(BattleUnit *, int *, int *, int, int);

static inline int SumContributions(BattleUnit *actor, int kind)
{
    Contributions group;
    unsigned int sum = 0;
    group.count = 0;
    int slot = 0;
    do {
        group.sources[slot] = 0;
        group.values[slot] = 0;
        ++slot;
    } while (slot < 2);
    group.count = BattleUnit_GetEffects(actor, group.values, group.sources, 0, kind);
    int index = 0;
    if (index < group.count) {
        do {
            sum += group.values[index];
            ++index;
        } while (index < group.count);
    }
    return (int)sum;
}

#endif
