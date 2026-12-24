#include "game/actor.h"
Actor;

extern "C" int Actor_ShowGlasses(Actor*, int);
extern "C" int Actor_SetAccessoryFlags(Actor *actor, int accessoryFlags, int p2)
{
    actor->accessoryFlags = accessoryFlags;
    actor->fA14 = p2;
    if (!((accessoryFlags & 1) == 0)) {
        int r1 = Actor_ShowGlasses(actor, 1);
        return r1;
    }
    int r0 = Actor_ShowGlasses(actor, 0);
    return r0;
}
