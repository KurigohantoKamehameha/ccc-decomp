#include "game/resident_data_funcs.h"

struct P2 {
    int a;
    int b;
};
extern "C" struct P2 g_ResidentEffects;
extern "C" struct P2 g_ResidentSoundBanks;

void ResidentData_InitGlobal(void)
{
    g_ResidentEffects.a = 0;
    g_ResidentEffects.b = 0;
    g_ResidentSoundBanks.a = 0;
    g_ResidentSoundBanks.b = 0;
}
