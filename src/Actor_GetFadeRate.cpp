#include "game/actor_funcs.h"

float Actor_GetFadeRate(Actor *actor)
{
    if (actor->fade.state == 0)
        return 1.0f;
    if (actor->fade.length == 0)
        return 1.0f;
    return (float)(actor->fade.time / actor->fade.length);
}
