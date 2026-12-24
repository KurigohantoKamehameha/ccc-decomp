#include "game/actor.h"

extern "C" int rand(void);
inline unsigned short rnd() { unsigned int s = (rand() * 0x343FD) + 0x269EC3; return (s >> 16) & 0x7FFF; }

extern "C" void func_0882A5C8(Actor *actor)
{
    actor->f3C0 = rnd() % 150 + 150;
}
