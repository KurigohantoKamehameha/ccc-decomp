#include "game/trigger_get.h"
#include "game/mob.h"
extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void TriggerGet_Draw(TriggerGet *triggerGet)
{
    if (triggerGet->state == 10)
        Mob_Draw(((struct Mob *)triggerGet->mob)->layout, 0.0f, 0.0f, 0);
}
