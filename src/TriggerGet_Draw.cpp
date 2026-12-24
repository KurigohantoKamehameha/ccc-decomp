#include "game/trigger_get.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/layout_funcs.h"

void TriggerGet_Draw(TriggerGet *triggerGet)
{
    if (triggerGet->state == 10)
        Mob_Draw(((struct Mob *)triggerGet->mob)->layout, 0.0f, 0.0f, 0);
}
