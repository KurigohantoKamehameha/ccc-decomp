#include "game/actor_funcs.h"

void Actor_SetAccessoryFlags(Actor *actor, int flags, int arg)
{
    actor->accessoryFlags = flags;
    actor->accessoryArg = arg;
    if (flags & 1)
        Actor_ShowGlasses(actor, 1);
    else
        Actor_ShowGlasses(actor, 0);
}
