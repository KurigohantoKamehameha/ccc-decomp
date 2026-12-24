#include "game/actor.h"

extern "C" void Effect_Delete(ActorEffect *);
inline bool Ready(ActorEffect *p) { return p->f0 && p->f4 && p->f8; }
extern "C" void Actor_DeleteStepEffects(Actor *actor)
{
    for (int i = 0; i < 8; i++) {
        if (actor->effects[i]) {
            if (Ready(actor->effects[i])) Effect_Delete(actor->effects[i]);
            actor->effects[i] = 0;
        }
    }
}
