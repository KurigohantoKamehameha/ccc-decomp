extern "C" {
#include "game/actor.h"
extern int Chara_GetKind(Actor *);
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

extern "C" void Chara_AddHpRatio(Actor *actor, float ratio)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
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
