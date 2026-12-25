#include "game/actor.h"
#include "game/blink_funcs.h"
#include "game/libc_funcs.h"
#include "game/rng.h"

static inline unsigned short NextRandom(void)
{
    unsigned int seed = rand() * 0x343FD + 0x269EC3;
    return (seed >> 16) & 0x7FFF;
}

int Blink_GetRandomWait(Actor *actor)
{
    return NextRandom() % 30 + 90;
}

int Blink_ShouldRepeat(Actor *actor)
{
    if (!actor->hiAgain) {
        Rng rng;
        if (rng.Next() % 10 < 2)
            return 1;
    }
    return 0;
}
