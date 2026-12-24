#include "game/actor.h"
#include "game/rng.h"

extern "C" int rand(void);
struct Range { char pad[0x34]; int low, high; int Pick() { int span = high - low; if (!span) span = low; return low + Rng().Next() % span; } };

extern "C" void Actor_ResetAiPause(Actor *actor)
{
    actor->pauseTimer = ((Range *)actor->aiParams)->Pick();
}
