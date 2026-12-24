#include "game/trigger_use.h"
#include "game/mob.h"
extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void TriggerUse_Draw(struct TriggerUse *s)
{
    if (s->state == 10)
        Mob_Draw(((struct Mob *)s->mob)->layout, 0.0f, 0.0f, 0);
}
