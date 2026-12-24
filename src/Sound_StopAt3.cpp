#include "game/at3_funcs.h"
#include "game/sound_funcs.h"
#include "game/at3_globals.h"

void Sound_StopAt3(int i)
{
    if (At3_IsPlaying(i)) {
        g_At3Stopping[i] = 1;
        g_At3States[i] = 0;
    }
}
