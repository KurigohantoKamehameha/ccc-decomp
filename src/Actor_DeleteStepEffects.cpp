#include "game/actor_funcs.h"
#include "game/effect_funcs.h"

inline bool Ready(ActorEffect *p)
{
    return p->data && p->list && p->tracks;
}

void Actor_DeleteStepEffects(Actor *actor)
{
    for (int i = 0; i < 8; i++) {
        if (actor->effects[i]) {
            if (Ready(actor->effects[i]))
                Effect_Delete((Effect *)actor->effects[i]);
            actor->effects[i] = 0;
        }
    }
}
