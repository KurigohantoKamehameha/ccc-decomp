#include "game/trigger_use.h"

extern "C" int g_Sound;
extern "C" int Sound_PlaySeIndex(int, int, int, void *, int, int);

extern "C" void TriggerUse_PlaySe(TriggerUse *triggerUse)
{
    if (((int *)triggerUse->mob)[8] == 0x1000) {
        int a = 0;
        Sound_PlaySeIndex(g_Sound, 0x1FA, a, 0, 0x7F, 0x40);
    }
}
