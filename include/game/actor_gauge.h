#ifndef GAME_ACTOR_GAUGE_H
#define GAME_ACTOR_GAUGE_H

extern "C" {
#include "game/actor.h"
extern int func_08826A4C(Actor *);
}

struct ShortGauge {
    char pad00[0x12];
    short maximum;
    short current;
};

struct WideGauge {
    char pad00[0x4C];
    int maximum;
    int f50;
    int current;
};

static inline int ClampVital(const int &value, const int &minimum, const int &limit)
{
    int result;
    if (value < minimum) {
        result = minimum;
    } else if (value > limit) {
        result = limit;
    } else {
        result = value;
    }
    return result;
}

static inline short ClampShort(const short &value, const int &minimum, const short &limit)
{
    return value < minimum ? minimum : value > limit ? limit : value;
}

#endif
