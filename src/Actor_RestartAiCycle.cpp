#include "game/actor_funcs.h"
#include "game/libc_funcs.h"

inline unsigned short rnd()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

void Actor_RestartAiCycle(Actor *actor)
{
    actor->aiCycleWait = rnd() % 150 + 150;
}
