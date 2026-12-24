#include "game/actor.h"

extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};
struct Range { char pad[0x34]; int low, high; int Pick() { int span = high - low; if (!span) span = low; return low + Random().Next() % span; } };

extern "C" void Actor_ResetAiPause(Actor *actor)
{
    actor->pauseTimer = ((Range *)actor->aiParams)->Pick();
}
