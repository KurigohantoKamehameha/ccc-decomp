#include "game/actor.h"

extern "C" void Actor_StartFade(Actor *actor, int state, int color, int length)
{
    actor->fade.state = state;
    actor->fade.from.v = actor->fade.cur.v;
    actor->fade.to.v = color;
    actor->fade.length = length;
    actor->fade.time = 0;
}
