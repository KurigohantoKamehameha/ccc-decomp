#include "game/at3_funcs.h"

extern "C" unsigned char g_At3Playing[];

int At3_IsPlaying(int i)
{
    if (!At3_IsValidChannel(i))
        return 0;
    return g_At3Playing[i] != 0;
}
