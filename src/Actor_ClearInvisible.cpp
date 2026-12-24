#include "game/actor_funcs.h"

extern "C" {
void Actor_ClearInvisible(Actor *actor)
{
    if (actor->stateFlags & ACTOR_STATE_INVISIBLE) {
        Actor_StartFade(actor, 0, 0xFFFFFFFF, 0);
        actor->model.alpha = 255;
        actor->model.flags |= 0x40;
        actor->stateFlags &= ~ACTOR_STATE_INVISIBLE;
    }
}
}
