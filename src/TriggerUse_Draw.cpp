#include "game/trigger_use.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/layout_funcs.h"

void TriggerUse_Draw(TriggerUse *triggerUse)
{
    if (triggerUse->state == 10)
        Mob_Draw(((struct Mob *)triggerUse->mob)->layout, 0.0f, 0.0f, 0);
}
