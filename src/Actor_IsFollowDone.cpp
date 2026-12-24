#include "game/actor.h"
struct S1 { char pad0[0x980]; int f980; };
extern "C" int Actor_IsFollowDone(Actor *actor)
{
    if (!((actor->followFlags & 1) != 0)) {
        return 1;
    }
    return (actor->followFlags & 2);
}
