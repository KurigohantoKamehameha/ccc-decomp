extern "C" {
#include "game/actor.h"
extern int func_08826A4C(Actor *);
}

struct ActorVitals {
    char pad00[0x48];
    int maximum;
    int f4C;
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

extern "C" void func_08826EBC(Actor *actor, float ratio)
{
    if (!actor->data) {
        return;
    }
    switch (func_08826A4C(actor)) {
    case 1: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}
