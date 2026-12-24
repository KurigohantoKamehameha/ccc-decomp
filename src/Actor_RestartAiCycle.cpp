#include "game/actor.h"

extern "C" int rand(void);
inline unsigned short rnd() { unsigned int s = (rand() * 0x343FD) + 0x269EC3; return (s >> 16) & 0x7FFF; }

extern "C" void Actor_RestartAiCycle(Actor *actor)
{
    actor->aiCycleWait = rnd() % 150 + 150;
}
