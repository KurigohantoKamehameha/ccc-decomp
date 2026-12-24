#include "game/at3_funcs.h"

extern "C" int g_At3Delays[];

void At3_UpdateDelay(int i)
{
    if (g_At3Delays[i] > 0)
        g_At3Delays[i]--;
}
