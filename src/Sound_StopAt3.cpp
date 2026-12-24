#include "game/at3_funcs.h"
#include "game/sound_funcs.h"

extern "C" unsigned char g_At3Stopping[];
extern "C" int g_At3States[];

void Sound_StopAt3(int i)
{
    if (At3_IsPlaying(i)) {
        g_At3Stopping[i] = 1;
        g_At3States[i] = 0;
    }
}
