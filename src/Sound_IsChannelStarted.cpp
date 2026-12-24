#include "game/sound_funcs.h"
#include "game/sound_globals.h"

int Sound_IsChannelStarted(void *o, int i)
{
    if (g_SoundChannelStarted[i])
        return 1;
    return 0;
}
