#include "game/sound_funcs.h"

extern "C" unsigned char g_SoundChannelStarted[];

int Sound_IsChannelStarted(void *o, int i)
{
    if (g_SoundChannelStarted[i])
        return 1;
    return 0;
}
