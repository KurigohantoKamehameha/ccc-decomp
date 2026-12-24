#include "game/actor.h"

struct EffectRef {
    ActorEffect *effect;
    EffectRef() : effect(0) {}
};

static inline bool IsAlive(ActorEffect *effect)
{
    return effect->data && effect->list && effect->tracks;
}

extern "C" void Actor_PruneStepEffects(Actor *actor)
{
    for (int i = 0; i < 8; i++) {
        if (actor->effects[i] && !IsAlive(actor->effects[i]))
            (EffectRef &)actor->effects[i] = EffectRef();
    }
}
