#include "game/at3_funcs.h"
#include "game/at3_globals.h"

void At3_UpdateDelay(int i)
{
    if (g_At3Delays[i] > 0)
        g_At3Delays[i]--;
}
