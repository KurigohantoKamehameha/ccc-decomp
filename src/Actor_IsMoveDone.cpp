#include "game/actor.h"

extern "C" int Actor_IsMoveDone(Actor *actor)
{
    if (actor->moving != 0) {
        return 0;
    }
    return 1;
}
