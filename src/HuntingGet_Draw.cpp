#include "game/hunting_get.h"
#include "game/mob.h"
extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void HuntingGet_Draw(struct HuntingGet *s)
{
    if (s->phase == 10)
        Mob_Draw(((struct Mob *)s->mob)->layout, 0.0f, 0.0f, 0);
}
