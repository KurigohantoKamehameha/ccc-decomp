#include "game/level_data_funcs.h"

struct P2 {
    int a;
    int b;
};
extern "C" struct P2 g_LevelSoundBanks;
extern "C" struct P2 g_LevelEffects;

void LevelData_InitGlobal(void)
{
    g_LevelSoundBanks.a = 0;
    g_LevelSoundBanks.b = 0;
    g_LevelEffects.a = 0;
    g_LevelEffects.b = 0;
}
