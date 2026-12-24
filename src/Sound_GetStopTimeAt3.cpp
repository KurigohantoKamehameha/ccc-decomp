#include "game/at3_funcs.h"
#include "game/sound_funcs.h"
#include "game/at3_globals.h"

int Sound_GetStopTimeAt3(int i)
{
    int r = 0;
    if (At3_IsValidChannel(i))
        r = g_At3Positions[i];
    return r;
}
