#include "game/actor.h"
extern "C" void Actor_ClearFollow(Actor *actor)
{
    actor->followFlags = 0;
}
