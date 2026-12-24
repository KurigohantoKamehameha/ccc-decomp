#include "game/actor_funcs.h"

void Actor_StartFadeFrom(Actor *actor, int state, int from, int to, int length)
{
    actor->fade.state = state;
    actor->fade.from.v = from;
    actor->fade.to.v = to;
    actor->fade.length = length;
    actor->fade.time = 0;
}
