#include "game/actor.h"

extern "C" int rand(void);
extern "C" void FieldEffect_Delete(void *);
struct Range { char pad[0x1C]; int low, high; int Pick() { int span = high - low; if (!span) span = low; return low + rand() % span; } };
extern "C" void Actor_ResetAiDash(Actor *s)
{
    s->dashTimer = ((Range *)s->aiParams)->Pick();
    s->aiFlags &= ~8u;
    if ((void *)s->fx) {
        FieldEffect_Delete((void *)s->fx);
        s->fx = 0;
    }
    s->speedScale = 1.0f;
}
