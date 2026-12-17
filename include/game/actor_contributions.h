#ifndef GAME_ACTOR_CONTRIBUTIONS_H
#define GAME_ACTOR_CONTRIBUTIONS_H

typedef struct Actor Actor;

typedef struct {
    int count;
    int values[2];
    int sources[2];
} Contributions;

extern int func_088637A4(Actor *, int *, int *, int, int);

static inline int SumContributions(Actor *actor, int kind)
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
    group.count = func_088637A4(actor, group.values, group.sources, 0, kind);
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
