#include "game/actor_funcs.h"

int Actor_HasAccessory(Actor *actor)
{
    if (!actor)
        return 0;
    if (!(Actor_GetAccessoryFlags(actor) & 1))
        return 0;
    return 1;
}
