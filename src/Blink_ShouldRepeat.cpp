#include "game/actor.h"

extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};

extern "C" int Blink_ShouldRepeat(Actor *actor)
{
    if (!actor->hiAgain) {
        Random r;
        if (r.Next() % 10 < 2)
            return 1;
    }
    return 0;
}
