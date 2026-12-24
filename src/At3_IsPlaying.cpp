#include "game/at3_funcs.h"
#include "game/at3_globals.h"

int At3_IsPlaying(int i)
{
    if (!At3_IsValidChannel(i))
        return 0;
    return g_At3Playing[i] != 0;
}
