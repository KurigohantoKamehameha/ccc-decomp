extern "C" {
#include "game/save.h"
extern const unsigned long long D_089A7A90;
extern const unsigned long long D_089A7A98;

void PlayTime_Tick(void)
{
    g_Save.playTime += D_089A7A90;
    if (g_Save.playTime > D_089A7A98) g_Save.playTime = D_089A7A98;
}

}
