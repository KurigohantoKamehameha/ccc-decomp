#include "game/trigger_use.h"
#include "game/sound_funcs.h"
#include "game/trigger_use_funcs.h"

extern "C" int g_Sound;

void TriggerUse_PlaySe(TriggerUse *triggerUse)
{
    if (((int *)triggerUse->mob)[8] == 0x1000) {
        int a = 0;
        Sound_PlaySeIndex((Sound *)g_Sound, 0x1FA, a, 0, 0x7F, 0x40);
    }
}
