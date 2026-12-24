#include "game/actor.h"

extern "C" float Actor_GetFadeRate(struct Actor *actor)
{
    if (actor->fade.state == 0) return 1.0f;
    if (actor->fade.length == 0) return 1.0f;
    return (float)(actor->fade.time / actor->fade.length);
}
