#include "game/actor.h"
#include "game/rng.h"
#include "game/blink_funcs.h"

int Blink_ShouldRepeat(Actor *actor)
{
    if (!actor->hiAgain) {
        Rng r;
        if (r.Next() % 10 < 2)
            return 1;
    }
    return 0;
}
