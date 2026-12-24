extern "C" {
#include "game/save.h"
#include "game/play_time_funcs.h"
extern const unsigned long long g_PlayTimeStep;
extern const unsigned long long g_PlayTimeMax;

void PlayTime_Tick(void)
{
    g_Save.playTime += g_PlayTimeStep;
    if (g_Save.playTime > g_PlayTimeMax)
        g_Save.playTime = g_PlayTimeMax;
}
}
