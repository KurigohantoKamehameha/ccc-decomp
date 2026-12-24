#include "game/actor.h"

extern "C" int rand(void);
extern "C" void FieldEffect_Delete(void *);
struct Range { char pad[0x1C]; int low, high; int Pick() { int span = high - low; if (!span) span = low; return low + rand() % span; } };
extern "C" void Actor_ResetAiDash(Actor *actor)
{
    actor->dashTimer = ((Range *)actor->aiParams)->Pick();
    actor->aiFlags &= ~8u;
    if ((void *)actor->fx) {
        FieldEffect_Delete((void *)actor->fx);
        actor->fx = 0;
    }
    actor->speedScale = 1.0f;
}
