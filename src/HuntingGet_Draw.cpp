#include "game/hunting_get.h"
#include "game/mob.h"
extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void HuntingGet_Draw(HuntingGet *huntingGet)
{
    if (huntingGet->phase == 10)
        Mob_Draw(((struct Mob *)huntingGet->mob)->layout, 0.0f, 0.0f, 0);
}
