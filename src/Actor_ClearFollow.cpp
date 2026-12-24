#include "game/actor.h"
struct S { char pad[0x980]; int v; };
extern "C" void Actor_ClearFollow(Actor *actor)
{
    actor->followFlags = 0;
}
